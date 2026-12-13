/* test_modules.c — host tests for config, appmgr, sysinfo, and the FTP server
 * (pure helpers + a real loopback round-trip: STOR then RETR). */
#define _DEFAULT_SOURCE
#include "config.h"
#include "appmgr.h"
#include "sysinfo.h"
#include "net/ftp.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

static int fails = 0, checks = 0;
#define CHECK(c,m) do { checks++; if(!(c)){ fails++; printf("  FAIL: %s\n", m);} } while(0)

static void test_config(void) {
  printf("config:\n");
  Config c; config_init(&c);
  CHECK(config_set(&c, "ftp_port", "2121") == 0, "set string");
  CHECK(config_set_int(&c, "cores", 8) == 0, "set int");
  CHECK(config_set_bool(&c, "ftp_on", 1) == 0, "set bool");
  CHECK(strcmp(config_get(&c, "ftp_port", "x"), "2121") == 0, "get string");
  CHECK(config_get_int(&c, "cores", 0) == 8, "get int");
  CHECK(config_get_bool(&c, "ftp_on", 0) == 1, "get bool");
  CHECK(config_get_int(&c, "missing", 42) == 42, "missing -> fallback");
  config_set(&c, "ftp_port", "5000");
  CHECK(strcmp(config_get(&c, "ftp_port", ""), "5000") == 0, "overwrite key");

  CfgEntry e;
  CHECK(config_parse_line("  # comment", &e) == 0, "comment line");
  CHECK(config_parse_line("", &e) == 0, "blank line");
  CHECK(config_parse_line("noequals", &e) < 0, "malformed line");
  CHECK(config_parse_line(" k = v ", &e) == 1 && !strcmp(e.key,"k") && !strcmp(e.val,"v"), "trim k=v");

  char path[] = "/tmp/raoufi_cfg_XXXXXX";
  int fd = mkstemp(path); if (fd >= 0) close(fd);
  CHECK(config_save(&c, path) == 0, "save");
  Config c2; CHECK(config_load(&c2, path) == 0, "load");
  CHECK(strcmp(config_get(&c2, "ftp_port", ""), "5000") == 0, "round-trip value");
  CHECK(config_get_int(&c2, "cores", 0) == 8, "round-trip int");
  unlink(path);
}

static void test_appmgr(void) {
  printf("appmgr:\n");
  CHECK(appmgr_valid_titleid("CUSA00001") == 1, "valid title id");
  CHECK(appmgr_valid_titleid("cusa00001") == 0, "lowercase invalid");
  CHECK(appmgr_valid_titleid("CUSA1") == 0, "too short invalid");
  CHECK(appmgr_valid_titleid("CUSA0001X") == 0, "trailing letter invalid");
  AppList l; appmgr_init(&l);
  CHECK(appmgr_add(&l, "CUSA12345", "Demo") == 0, "add valid");
  CHECK(appmgr_add(&l, "bad", "x") < 0, "reject invalid");
  CHECK(appmgr_count(&l) == 1, "count");
  CHECK(strcmp(appmgr_get(&l, 0)->name, "Demo") == 0, "get name");
  CHECK(appmgr_launch("bad") < 0, "launch rejects bad id");
}

static void test_sysinfo(void) {
  printf("sysinfo:\n");
  SysInfo si; sysinfo_collect(&si);
  CHECK(si.app_version[0] != '\0', "app version set");
  CHECK(si.build_date[0] != '\0', "build date set");
  CHECK(si.cpu_cores > 0, "cpu cores detected");
}

static void test_ftp_pure(void) {
  printf("ftp (pure):\n");
  char verb[16], arg[512];
  CHECK(ftp_parse_command("retr file.bin\r\n", verb, 16, arg, 512) == 1
        && !strcmp(verb, "RETR") && !strcmp(arg, "file.bin"), "parse verb+arg uppercased");
  CHECK(ftp_parse_command("PWD\r\n", verb, 16, arg, 512) == 1 && !strcmp(verb,"PWD") && arg[0]=='\0', "parse no-arg");
  char tup[48];
  CHECK(ftp_pasv_format(0x7F000001u, 0x1234, tup, sizeof(tup)) > 0
        && !strcmp(tup, "127,0,0,1,18,52"), "pasv tuple format");
  char out[1024];
  CHECK(ftp_resolve_path("/root", "/", "a/b", out, sizeof(out)) == 0
        && !strcmp(out, "/root/a/b"), "resolve join");
  CHECK(ftp_resolve_path("/root", "/sub", "..", out, sizeof(out)) == 0
        && !strcmp(out, "/root"), "resolve parent within root");
  CHECK(ftp_resolve_path("/root", "/", "..", out, sizeof(out)) < 0, "resolve rejects escape");
  CHECK(ftp_resolve_path("/root", "/", "../../etc", out, sizeof(out)) < 0, "resolve rejects deep escape");
}

/* ---- tiny FTP client for the round-trip ---- */
static int creadline(int fd, char *b, int cap) {
  int n = 0; char c;
  while (n < cap - 1) { int r = recv(fd, &c, 1, 0); if (r <= 0) return -1; if (c == '\n') break; if (c!='\r') b[n++]=c; }
  b[n] = '\0'; return n;
}
static void csend(int fd, const char *s) { send(fd, s, strlen(s), 0); }

static int connect_port(int port) {
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in a; memset(&a,0,sizeof(a));
  a.sin_family=AF_INET; a.sin_port=htons((unsigned short)port);
  inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);
  if (connect(fd,(struct sockaddr*)&a,sizeof(a))<0){ close(fd); return -1; }
  return fd;
}
static int parse_pasv_port(const char *reply) {
  const char *p = strchr(reply, '('); if (!p) return -1;
  int h1,h2,h3,h4,p1,p2;
  if (sscanf(p+1, "%d,%d,%d,%d,%d,%d", &h1,&h2,&h3,&h4,&p1,&p2) != 6) return -1;
  return p1*256 + p2;
}

static void test_ftp_roundtrip(void) {
  printf("ftp (round-trip):\n");
  char root[] = "/tmp/raoufi_ftp_XXXXXX";
  if (!mkdtemp(root)) { printf("  FAIL: mkdtemp\n"); fails++; return; }

  FtpServer *s = ftp_create(root, 0, NULL, NULL); /* port 0 -> ephemeral */
  CHECK(s != NULL, "create server");
  CHECK(ftp_start(s) == 0, "start server");
  int port = ftp_port(s);
  CHECK(port > 0, "ephemeral port assigned");

  int ctrl = connect_port(port);
  CHECK(ctrl >= 0, "connect control");
  char r[600];
  creadline(ctrl, r, sizeof(r)); CHECK(strncmp(r,"220",3)==0, "220 banner");
  csend(ctrl, "USER ps4\r\n");  creadline(ctrl, r, sizeof(r));
  csend(ctrl, "PASS x\r\n");    creadline(ctrl, r, sizeof(r)); CHECK(strncmp(r,"230",3)==0, "230 login");
  csend(ctrl, "PWD\r\n");       creadline(ctrl, r, sizeof(r)); CHECK(strncmp(r,"257",3)==0, "257 pwd");
  csend(ctrl, "MKD sub\r\n");   creadline(ctrl, r, sizeof(r)); CHECK(strncmp(r,"257",3)==0, "257 mkd");
  csend(ctrl, "CWD sub\r\n");   creadline(ctrl, r, sizeof(r)); CHECK(strncmp(r,"250",3)==0, "250 cwd");

  /* STOR hello.txt */
  csend(ctrl, "PASV\r\n");      creadline(ctrl, r, sizeof(r)); CHECK(strncmp(r,"227",3)==0, "227 pasv");
  int dport = parse_pasv_port(r); CHECK(dport>0, "parsed pasv port");
  int d = connect_port(dport);  CHECK(d>=0, "connect data (stor)");
  csend(ctrl, "STOR hello.txt\r\n"); creadline(ctrl, r, sizeof(r)); CHECK(strncmp(r,"150",3)==0, "150 stor");
  const char *payload = "hello-raoufi";
  send(d, payload, strlen(payload), 0); close(d);
  creadline(ctrl, r, sizeof(r)); CHECK(strncmp(r,"226",3)==0, "226 stor done");

  /* file exists on disk at root/sub/hello.txt */
  char fpath[600]; snprintf(fpath,sizeof(fpath), "%s/sub/hello.txt", root);
  struct stat st; CHECK(stat(fpath,&st)==0 && (long)st.st_size==(long)strlen(payload), "stored file on disk");

  /* RETR it back */
  csend(ctrl, "PASV\r\n");      creadline(ctrl, r, sizeof(r)); CHECK(strncmp(r,"227",3)==0, "227 pasv 2");
  dport = parse_pasv_port(r);
  d = connect_port(dport);      CHECK(d>=0, "connect data (retr)");
  csend(ctrl, "RETR hello.txt\r\n"); creadline(ctrl, r, sizeof(r)); CHECK(strncmp(r,"150",3)==0, "150 retr");
  char got[64]; int gn = recv(d, got, sizeof(got)-1, 0); if (gn<0) gn=0; got[gn]='\0'; close(d);
  creadline(ctrl, r, sizeof(r)); CHECK(strncmp(r,"226",3)==0, "226 retr done");
  CHECK(strcmp(got, payload)==0, "retrieved content matches stored");

  csend(ctrl, "QUIT\r\n");      creadline(ctrl, r, sizeof(r)); CHECK(strncmp(r,"221",3)==0, "221 bye");
  close(ctrl);
  ftp_stop(s); ftp_destroy(s);

  /* cleanup */
  unlink(fpath);
  char subp[600]; snprintf(subp,sizeof(subp), "%s/sub", root); rmdir(subp); rmdir(root);
}

int main(void) {
  test_config();
  test_appmgr();
  test_sysinfo();
  test_ftp_pure();
  test_ftp_roundtrip();
  printf("\n%d checks, %d failures\n", checks, fails);
  return fails ? 1 : 0;
}
