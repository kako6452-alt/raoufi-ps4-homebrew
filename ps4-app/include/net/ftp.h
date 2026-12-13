/*
 * ftp.h — minimal FTP server for RAOUFI PS4 (file transfer to/from the console).
 *
 * Portable: standard POSIX sockets + pthreads (provided by OpenOrbis' libc/
 * posix layer on PS4, and natively on the host for testing). This is an
 * ordinary network file server — it does not touch the kernel or security.
 * Write access is bounded to the configured root directory.
 */
#ifndef RAOUFI_FTP_H
#define RAOUFI_FTP_H

typedef struct FtpServer FtpServer;

/* Create a server bound (on start) to 0.0.0.0:port, serving 'root'. user/pass
 * may be NULL for anonymous. Nothing is opened until ftp_start(). */
FtpServer *ftp_create(const char *root, int port, const char *user, const char *pass);
void       ftp_destroy(FtpServer *s);

/* Start/stop the accept loop (runs on its own thread). ftp_start returns 0 on
 * success (socket bound + listening), <0 otherwise. */
int        ftp_start(FtpServer *s);
void       ftp_stop(FtpServer *s);

int        ftp_is_running(const FtpServer *s);
int        ftp_port(const FtpServer *s);

/* ---- pure helpers, exposed for unit tests (no sockets) ---- */

/* Split "VERB arg\r\n" into verb (upper-cased) and arg. Returns 1 if a verb
 * was parsed, 0 if the line was empty. */
int ftp_parse_command(const char *line, char *verb, int vcap, char *arg, int acap);

/* Format a PASV 227 address tuple "h1,h2,h3,h4,p1,p2" for ip (host order) and
 * port. Returns the number of bytes written (excluding NUL), or <0. */
int ftp_pasv_format(unsigned ip, int port, char *out, int cap);

/* Resolve 'arg' against root+cwd into an absolute path that stays inside root
 * (rejects escaping via ".."). Writes to out. Returns 0 ok, <0 if it escapes.
 * cwd is relative to root and starts with '/'. */
int ftp_resolve_path(const char *root, const char *cwd, const char *arg,
                     char *out, int cap);

#endif
