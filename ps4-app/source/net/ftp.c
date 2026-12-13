/* ftp.c — minimal single-client FTP server (POSIX sockets + pthread).
 * Portable across the host (for testing) and OpenOrbis (posix portlib).
 * Ordinary network file server; no kernel/security interaction. */
#include "net/ftp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <dirent.h>

struct FtpServer {
  int   port;
  char  root[512];
  char  user[64];
  char  pass[64];
  int   have_auth;
  int   listen_fd;
  volatile int running;
  pthread_t thr;
  int   started;
};

/* ---------------- pure helpers (tested) ---------------- */
int ftp_parse_command(const char *line, char *verb, int vcap, char *arg, int acap) {
  if (verb && vcap) verb[0] = '\0';
  if (arg && acap) arg[0] = '\0';
  if (!line) return 0;
  while (*line == ' ') line++;
  int n = 0;
  while (*line && *line != ' ' && *line != '\r' && *line != '\n') {
    if (verb && n < vcap - 1) verb[n++] = (char)toupper((unsigned char)*line);
    line++;
  }
  if (verb && vcap) verb[n < vcap ? n : vcap - 1] = '\0';
  if (n == 0) return 0;
  while (*line == ' ') line++;
  int m = 0;
  while (*line && *line != '\r' && *line != '\n') {
    if (arg && m < acap - 1) arg[m++] = *line;
    line++;
  }
  if (arg && acap) arg[m < acap ? m : acap - 1] = '\0';
  return 1;
}

int ftp_pasv_format(unsigned ip, int port, char *out, int cap) {
  if (!out || cap <= 0) return -1;
  int h1 = (ip >> 24) & 0xFF, h2 = (ip >> 16) & 0xFF;
  int h3 = (ip >> 8) & 0xFF,  h4 = ip & 0xFF;
  int p1 = (port >> 8) & 0xFF, p2 = port & 0xFF;
  int w = snprintf(out, cap, "%d,%d,%d,%d,%d,%d", h1, h2, h3, h4, p1, p2);
  return (w > 0 && w < cap) ? w : -1;
}

/* Normalize a virtual path (relative to root, leading '/') into 'out'.
 * Returns 0 ok, <0 if a ".." escapes above root. */
static int normalize_virtual(const char *cwd, const char *arg, char *vout, int cap) {
  char tmp[1024];
  if (arg && arg[0] == '/')
    snprintf(tmp, sizeof(tmp), "%s", arg);
  else if (arg && arg[0])
    snprintf(tmp, sizeof(tmp), "%s/%s", (cwd && cwd[0]) ? cwd : "/", arg);
  else
    snprintf(tmp, sizeof(tmp), "%s", (cwd && cwd[0]) ? cwd : "/");

  char *segs[128]; int ns = 0;
  for (char *p = strtok(tmp, "/"); p; p = strtok(NULL, "/")) {
    if (strcmp(p, ".") == 0) continue;
    if (strcmp(p, "..") == 0) {
      if (ns == 0) return -1;      /* escapes above root */
      ns--; continue;
    }
    if (ns < 128) segs[ns++] = p;
  }
  int w = 0; vout[0] = '\0';
  if (ns == 0) { snprintf(vout, cap, "/"); return 0; }
  for (int i = 0; i < ns; i++)
    w += snprintf(vout + w, (cap - w > 0) ? cap - w : 0, "/%s", segs[i]);
  return 0;
}

int ftp_resolve_path(const char *root, const char *cwd, const char *arg,
                     char *out, int cap) {
  char v[1024];
  if (normalize_virtual(cwd, arg, v, sizeof(v)) < 0) return -1;
  int w = snprintf(out, cap, "%s%s", root ? root : "", (strcmp(v, "/") == 0) ? "" : v);
  if (w <= 0 || w >= cap) return -1;
  return 0;
}

/* ---------------- socket session ---------------- */
static void send_line(int fd, const char *s) { if (fd >= 0) send(fd, s, strlen(s), 0); }

static int read_line(int fd, char *buf, int cap) {
  int n = 0; char c;
  while (n < cap - 1) {
    int r = recv(fd, &c, 1, 0);
    if (r <= 0) return (n > 0) ? n : -1;
    if (c == '\n') break;
    buf[n++] = c;
  }
  buf[n] = '\0';
  return n;
}

/* Open a passive data listener; returns fd and fills *dport (host order). */
static int open_pasv(int *dport) {
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  if (fd < 0) return -1;
  struct sockaddr_in a; memset(&a, 0, sizeof(a));
  a.sin_family = AF_INET; a.sin_addr.s_addr = INADDR_ANY; a.sin_port = 0;
  if (bind(fd, (struct sockaddr *)&a, sizeof(a)) < 0 || listen(fd, 1) < 0) { close(fd); return -1; }
  struct sockaddr_in got; socklen_t gl = sizeof(got);
  if (getsockname(fd, (struct sockaddr *)&got, &gl) < 0) { close(fd); return -1; }
  *dport = ntohs(got.sin_port);
  return fd;
}

static void list_dir(int data_fd, const char *abs) {
  DIR *d = opendir(abs);
  if (!d) return;
  struct dirent *e;
  char line[600];
  while ((e = readdir(d)) != NULL) {
    if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0) continue;
    char full[1024]; snprintf(full, sizeof(full), "%s/%s", abs, e->d_name);
    struct stat st; int isdir = 0; long sz = 0;
    if (stat(full, &st) == 0) { isdir = S_ISDIR(st.st_mode); sz = (long)st.st_size; }
    snprintf(line, sizeof(line), "%crw-r--r-- 1 ps4 ps4 %10ld Jan 01 00:00 %s\r\n",
             isdir ? 'd' : '-', sz, e->d_name);
    send(data_fd, line, strlen(line), 0);
  }
  closedir(d);
}

static void session(FtpServer *s, int cfd) {
  char cwd[512] = "/";
  int authed = s->have_auth ? 0 : 1;
  int pasv_fd = -1, pasv_port = 0;
  unsigned local_ip = 0;
  struct sockaddr_in la; socklen_t ll = sizeof(la);
  if (getsockname(cfd, (struct sockaddr *)&la, &ll) == 0) local_ip = ntohl(la.sin_addr.s_addr);

  send_line(cfd, "220 RAOUFI PS4 FTP ready\r\n");
  char line[600], verb[16], arg[512];
  while (s->running && read_line(cfd, line, sizeof(line)) >= 0) {
    if (!ftp_parse_command(line, verb, sizeof(verb), arg, sizeof(arg))) continue;

    if (!strcmp(verb, "USER")) { send_line(cfd, "331 Need password\r\n"); }
    else if (!strcmp(verb, "PASS")) {
      if (!s->have_auth || (!strcmp(arg, s->pass))) { authed = 1; send_line(cfd, "230 Logged in\r\n"); }
      else send_line(cfd, "530 Login incorrect\r\n");
    }
    else if (!authed) { send_line(cfd, "530 Please login\r\n"); }
    else if (!strcmp(verb, "SYST")) { send_line(cfd, "215 UNIX Type: L8\r\n"); }
    else if (!strcmp(verb, "FEAT")) { send_line(cfd, "211-Features\r\n SIZE\r\n211 End\r\n"); }
    else if (!strcmp(verb, "TYPE")) { send_line(cfd, "200 OK\r\n"); }
    else if (!strcmp(verb, "NOOP")) { send_line(cfd, "200 OK\r\n"); }
    else if (!strcmp(verb, "PWD"))  { char r[560]; snprintf(r, sizeof(r), "257 \"%s\"\r\n", cwd); send_line(cfd, r); }
    else if (!strcmp(verb, "CWD") || !strcmp(verb, "CDUP")) {
      const char *a = strcmp(verb, "CDUP") ? arg : "..";
      char vv[1024], abs[1024];
      if (normalize_virtual(cwd, a, vv, sizeof(vv)) == 0 &&
          ftp_resolve_path(s->root, cwd, a, abs, sizeof(abs)) == 0) {
        struct stat st;
        if (stat(abs, &st) == 0 && S_ISDIR(st.st_mode)) {
          strncpy(cwd, vv, sizeof(cwd) - 1); cwd[sizeof(cwd) - 1] = '\0';
          send_line(cfd, "250 OK\r\n");
        } else send_line(cfd, "550 No such directory\r\n");
      } else send_line(cfd, "550 Invalid path\r\n");
    }
    else if (!strcmp(verb, "PASV")) {
      if (pasv_fd >= 0) close(pasv_fd);
      pasv_fd = open_pasv(&pasv_port);
      if (pasv_fd < 0) { send_line(cfd, "425 Cannot open data connection\r\n"); }
      else {
        char tup[48], r[96];
        ftp_pasv_format(local_ip, pasv_port, tup, sizeof(tup));
        snprintf(r, sizeof(r), "227 Entering Passive Mode (%s)\r\n", tup);
        send_line(cfd, r);
      }
    }
    else if (!strcmp(verb, "LIST") || !strcmp(verb, "NLST")) {
      char abs[1024];
      if (pasv_fd < 0) { send_line(cfd, "425 Use PASV first\r\n"); }
      else if (ftp_resolve_path(s->root, cwd, "", abs, sizeof(abs)) == 0) {
        send_line(cfd, "150 Here comes the listing\r\n");
        int dfd = accept(pasv_fd, NULL, NULL);
        if (dfd >= 0) { list_dir(dfd, abs); close(dfd); }
        close(pasv_fd); pasv_fd = -1;
        send_line(cfd, "226 Directory send OK\r\n");
      } else send_line(cfd, "550 Invalid path\r\n");
    }
    else if (!strcmp(verb, "RETR")) {
      char abs[1024];
      if (pasv_fd < 0) { send_line(cfd, "425 Use PASV first\r\n"); }
      else if (ftp_resolve_path(s->root, cwd, arg, abs, sizeof(abs)) == 0) {
        int ffd = open(abs, O_RDONLY);
        if (ffd < 0) { send_line(cfd, "550 Cannot open file\r\n"); close(pasv_fd); pasv_fd = -1; }
        else {
          send_line(cfd, "150 Opening data connection\r\n");
          int dfd = accept(pasv_fd, NULL, NULL);
          if (dfd >= 0) {
            char b[8192]; int r;
            while ((r = read(ffd, b, sizeof(b))) > 0) send(dfd, b, r, 0);
            close(dfd);
          }
          close(ffd); close(pasv_fd); pasv_fd = -1;
          send_line(cfd, "226 Transfer complete\r\n");
        }
      } else send_line(cfd, "550 Invalid path\r\n");
    }
    else if (!strcmp(verb, "STOR")) {
      char abs[1024];
      if (pasv_fd < 0) { send_line(cfd, "425 Use PASV first\r\n"); }
      else if (ftp_resolve_path(s->root, cwd, arg, abs, sizeof(abs)) == 0) {
        int ffd = open(abs, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (ffd < 0) { send_line(cfd, "550 Cannot create file\r\n"); close(pasv_fd); pasv_fd = -1; }
        else {
          send_line(cfd, "150 Ready to receive\r\n");
          int dfd = accept(pasv_fd, NULL, NULL);
          if (dfd >= 0) {
            char b[8192]; int r;
            while ((r = recv(dfd, b, sizeof(b), 0)) > 0) write(ffd, b, r);
            close(dfd);
          }
          close(ffd); close(pasv_fd); pasv_fd = -1;
          send_line(cfd, "226 Transfer complete\r\n");
        }
      } else send_line(cfd, "550 Invalid path\r\n");
    }
    else if (!strcmp(verb, "DELE")) {
      char abs[1024];
      if (ftp_resolve_path(s->root, cwd, arg, abs, sizeof(abs)) == 0 && unlink(abs) == 0)
        send_line(cfd, "250 Deleted\r\n");
      else send_line(cfd, "550 Delete failed\r\n");
    }
    else if (!strcmp(verb, "MKD")) {
      char abs[1024];
      if (ftp_resolve_path(s->root, cwd, arg, abs, sizeof(abs)) == 0 && mkdir(abs, 0755) == 0)
        send_line(cfd, "257 Directory created\r\n");
      else send_line(cfd, "550 Create failed\r\n");
    }
    else if (!strcmp(verb, "RMD")) {
      char abs[1024];
      if (ftp_resolve_path(s->root, cwd, arg, abs, sizeof(abs)) == 0 && rmdir(abs) == 0)
        send_line(cfd, "250 Removed\r\n");
      else send_line(cfd, "550 Remove failed\r\n");
    }
    else if (!strcmp(verb, "SIZE")) {
      char abs[1024]; struct stat st;
      if (ftp_resolve_path(s->root, cwd, arg, abs, sizeof(abs)) == 0 && stat(abs, &st) == 0) {
        char r[48]; snprintf(r, sizeof(r), "213 %ld\r\n", (long)st.st_size); send_line(cfd, r);
      } else send_line(cfd, "550 Not found\r\n");
    }
    else if (!strcmp(verb, "QUIT")) { send_line(cfd, "221 Bye\r\n"); break; }
    else { send_line(cfd, "502 Not implemented\r\n"); }
  }
  if (pasv_fd >= 0) close(pasv_fd);
  close(cfd);
}

static void *accept_loop(void *arg) {
  FtpServer *s = (FtpServer *)arg;
  while (s->running) {
    int cfd = accept(s->listen_fd, NULL, NULL);
    if (cfd < 0) break;             /* listen socket closed by ftp_stop */
    session(s, cfd);
  }
  return NULL;
}

/* ---------------- lifecycle ---------------- */
FtpServer *ftp_create(const char *root, int port, const char *user, const char *pass) {
  FtpServer *s = (FtpServer *)calloc(1, sizeof(FtpServer));
  if (!s) return NULL;
  s->port = port > 0 ? port : 2121;
  s->listen_fd = -1;
  snprintf(s->root, sizeof(s->root), "%s", (root && root[0]) ? root : "/");
  if (user && user[0]) { snprintf(s->user, sizeof(s->user), "%s", user);
                         snprintf(s->pass, sizeof(s->pass), "%s", pass ? pass : ""); s->have_auth = 1; }
  return s;
}

int ftp_start(FtpServer *s) {
  if (!s || s->started) return -1;
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  if (fd < 0) return -1;
  int yes = 1; setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
  struct sockaddr_in a; memset(&a, 0, sizeof(a));
  a.sin_family = AF_INET; a.sin_addr.s_addr = INADDR_ANY; a.sin_port = htons((unsigned short)s->port);
  if (bind(fd, (struct sockaddr *)&a, sizeof(a)) < 0 || listen(fd, 1) < 0) { close(fd); return -1; }
  if (s->port == 0) { struct sockaddr_in g; socklen_t gl = sizeof(g);
    if (getsockname(fd, (struct sockaddr *)&g, &gl) == 0) s->port = ntohs(g.sin_port); }
  s->listen_fd = fd; s->running = 1;
  if (pthread_create(&s->thr, NULL, accept_loop, s) != 0) {
    s->running = 0; close(fd); s->listen_fd = -1; return -1;
  }
  s->started = 1;
  return 0;
}

void ftp_stop(FtpServer *s) {
  if (!s || !s->started) return;
  s->running = 0;
  if (s->listen_fd >= 0) { shutdown(s->listen_fd, SHUT_RDWR); close(s->listen_fd); s->listen_fd = -1; }
  pthread_join(s->thr, NULL);
  s->started = 0;
}

void ftp_destroy(FtpServer *s) { if (!s) return; if (s->started) ftp_stop(s); free(s); }
int  ftp_is_running(const FtpServer *s) { return s && s->running; }
int  ftp_port(const FtpServer *s) { return s ? s->port : 0; }
