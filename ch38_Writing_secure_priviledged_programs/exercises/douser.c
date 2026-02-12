#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pwd.h>
#include <crypt.h>
#include <sys/types.h>
#include <grp.h>
#include <errno.h>
#include <fcntl.h>
#include <shadow.h>
#include <termios.h>
#include <sys/stat.h>

#define MAXPASS 512

/* read a password from /dev/tty (preferred) or stdin if tty open fails */
static int get_password_noecho(const char *prompt, char *buf, size_t bufsiz)
{
    struct termios oldt, newt;
    ssize_t n;
    int fd = -1;
    int using_tty = 0;

    /* try to open controlling terminal first */
    fd = open("/dev/tty", O_RDWR | O_CLOEXEC);
    if (fd >= 0) {
        using_tty = 1;
    } else {
        /* fall back to STDIN */
        fd = STDIN_FILENO;
        if (!isatty(fd)) {
            /* no terminal available */
            return -1;
        }
    }

    if (tcgetattr(fd, &oldt) == -1) {
        if (using_tty) close(fd);
        return -1;
    }
    newt = oldt;
    newt.c_lflag &= ~(ECHO);
    if (tcsetattr(fd, TCSAFLUSH, &newt) == -1) {
        if (using_tty) close(fd);
        return -1;
    }

    if (write(fd, prompt, strlen(prompt)) == -1) {
        tcsetattr(fd, TCSAFLUSH, &oldt);
        if (using_tty) close(fd);
        return -1;
    }

    n = read(fd, buf, bufsiz - 1);

    /* restore terminal */
    tcsetattr(fd, TCSAFLUSH, &oldt);

    if (using_tty) close(fd);

    if (n <= 0) return -1;
    if (buf[n - 1] == '\n') n--;
    buf[n] = '\0';

    /* print newline to stderr/stdout via STDOUT_FILENO */
    write(STDOUT_FILENO, "\n", 1);

    return 0;
}

int main(int argc, char *argv[])
{
    char *target_user = "root";
    int prog_index = 1;

    if (argc > 2 && strcmp(argv[1], "-u") == 0) {
        target_user = argv[2];
        prog_index = 3;
    }

    if (argc <= prog_index) {
        fprintf(stderr, "Usage: %s [-u user] program-file [args...]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    printf("Target user: %s\n", target_user);
    printf("Program to run: %s\n", argv[prog_index]);

    struct passwd *pw = getpwnam(target_user);
    if (pw == NULL) {
        fprintf(stderr, "Unknown user: %s\n", target_user);
        exit(EXIT_FAILURE);
    }

    printf("User %s has UID=%d, GID=%d\n",
           target_user, (int)pw->pw_uid, (int)pw->pw_gid);

    /* shadow lookup */
    errno = 0;
    struct spwd *sp = getspnam(target_user);
    if (sp == NULL) {
        if (errno == EACCES) {
            fprintf(stderr, "douser: cannot read shadow file: permission denied\n");
        } else {
            fprintf(stderr, "douser: no shadow entry for %s\n", target_user);
        }
        exit(EXIT_FAILURE);
    }

    char passbuf[MAXPASS];
    if (get_password_noecho("Password: ", passbuf, sizeof(passbuf)) != 0) {
        fprintf(stderr, "Failed to read password (no controlling terminal?)\n");
        memset(passbuf, 0, sizeof(passbuf));
        exit(EXIT_FAILURE);
    }

    char *enc = crypt(passbuf, sp->sp_pwdp);
    memset(passbuf, 0, sizeof(passbuf)); /* clear plaintext password */

    if (enc == NULL) {
        perror("crypt");
        exit(EXIT_FAILURE);
    }

    if (strcmp(enc, sp->sp_pwdp) != 0) {
        fprintf(stderr, "Authentication failure\n");
        exit(EXIT_FAILURE);
    }

    printf("Authentication successful for user %s\n", target_user);

    /* --- privilege drop and environment hardening --- */

    /* set supplementary groups first (must be done while still root) */
    if (initgroups(pw->pw_name, pw->pw_gid) != 0) {
        perror("initgroups");
        exit(EXIT_FAILURE);
    }

    /* set primary GID */
    if (setgid(pw->pw_gid) != 0) {
        perror("setgid");
        exit(EXIT_FAILURE);
    }

    /* drop privileges to target UID */
    if (setuid(pw->pw_uid) != 0) {
        perror("setuid");
        exit(EXIT_FAILURE);
    }

    /* sanitize a few risky environment variables (important for setuid binaries) */
    unsetenv("LD_PRELOAD");
    unsetenv("LD_LIBRARY_PATH");
    /* optionally sanitize PATH or set to a safe default */
    setenv("PATH", "/usr/bin:/bin", 1);

    if (pw->pw_dir != NULL) setenv("HOME", pw->pw_dir, 1);
    if (pw->pw_name != NULL) setenv("LOGNAME", pw->pw_name, 1);
    if (pw->pw_shell != NULL) setenv("SHELL", pw->pw_shell, 1);

    if (pw->pw_dir != NULL && chdir(pw->pw_dir) != 0) {
        /* non-fatal */
    }

    /* prepare argv for exec */
    char **child_argv = &argv[prog_index];

    /* execvp so that PATH is used; or use execv with absolute path requirement */
    execvp(child_argv[0], child_argv);

    perror("execvp");
    exit(EXIT_FAILURE);

    return 0;
}

