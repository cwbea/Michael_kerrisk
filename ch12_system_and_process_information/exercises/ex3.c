#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/types.h>

// Function to check if a string is all digits (PID directories in /proc are numbers)
int is_number(const char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] < '0' || s[i] > '9')
            return 0;
    }
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *pathname = argv[1]; // file we are searching for
    DIR *procDir = opendir("/proc");
    if (procDir == NULL) {
        perror("opendir /proc");
        exit(EXIT_FAILURE);
    }

    struct dirent *entry;
    while ((entry = readdir(procDir)) != NULL) {
        if (!is_number(entry->d_name))
            continue; // skip non-PID entries

        char fdPath[256];
        snprintf(fdPath, sizeof(fdPath), "/proc/%s/fd", entry->d_name);

        DIR *fdDir = opendir(fdPath);
        if (fdDir == NULL)
            continue; // some processes may not allow access

        struct dirent *fdEntry;
        while ((fdEntry = readdir(fdDir)) != NULL) {
            if (strcmp(fdEntry->d_name, ".") == 0 || strcmp(fdEntry->d_name, "..") == 0)
                continue;

            char linkPath[512];
            char linkTarget[512];
            snprintf(linkPath, sizeof(linkPath), "%s/%s", fdPath, fdEntry->d_name);

            ssize_t len = readlink(linkPath, linkTarget, sizeof(linkTarget) - 1);
            if (len == -1)
                continue;

            linkTarget[len] = '\0';

            // Compare against the given filename
            if (strcmp(linkTarget, pathname) == 0) {
                printf("PID %s has %s open (fd %s)\n", entry->d_name, pathname, fdEntry->d_name);
            }
        }

        closedir(fdDir);
    }

    closedir(procDir);
    return 0;
}

