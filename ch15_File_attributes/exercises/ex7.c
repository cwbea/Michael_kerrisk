#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/fs.h>

int main(int argc, char *argv[]) {
    int fd;
    int flags;

    if (argc < 3) {
        fprintf(stderr, "Usage: %s [+/-][attribute] file...\n", argv[0]);
        fprintf(stderr, "Attributes: i (immutable), a (append-only)\n");
        exit(EXIT_FAILURE);
    }

    char *opt = argv[1];

    for (int i = 2; i < argc; i++) {
        fd = open(argv[i], O_RDONLY);
        if (fd == -1) {
            perror("open");
            continue;
        }

        if (ioctl(fd, FS_IOC_GETFLAGS, &flags) == -1) {
            perror("ioctl-get");
            close(fd);
            continue;
        }

        if (opt[0] == '+') {
            if (opt[1] == 'i') {
                flags |= FS_IMMUTABLE_FL;
            } else if (opt[1] == 'a') {
                flags |= FS_APPEND_FL;
            }
        } else if (opt[0] == '-') {
            if (opt[1] == 'i') {
                flags &= ~FS_IMMUTABLE_FL;
            } else if (opt[1] == 'a') {
                flags &= ~FS_APPEND_FL;
            }
        }

        if (ioctl(fd, FS_IOC_SETFLAGS, &flags) == -1) {
            perror("ioctl-set");
        }

        close(fd);
    }

    exit(EXIT_SUCCESS);
}

