#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define BUF_SIZE 1024   // size of temporary buffer

// Function to implement tail
void tail(const char *filename, int num_lines) {
    int fd;
    off_t file_size;
    char buffer[BUF_SIZE];
    int newline_count = 0;
    off_t pos;

    // Open file in read-only mode
    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Get file size
    file_size = lseek(fd, 0, SEEK_END);
    if (file_size == -1) {
        perror("lseek");
        close(fd);
        exit(EXIT_FAILURE);
    }

    pos = file_size;
    int i;

    // Move backwards until we find num_lines newlines
    while (pos > 0 && newline_count <= num_lines) {
        int to_read = (pos >= BUF_SIZE) ? BUF_SIZE : pos;
        pos -= to_read;

        // Move file pointer and read
        if (lseek(fd, pos, SEEK_SET) == -1) {
            perror("lseek");
            close(fd);
            exit(EXIT_FAILURE);
        }

        int bytes_read = read(fd, buffer, to_read);
        if (bytes_read == -1) {
            perror("read");
            close(fd);
            exit(EXIT_FAILURE);
        }

        // Count newlines backwards
        for (i = bytes_read - 1; i >= 0; i--) {
            if (buffer[i] == '\n') {
                newline_count++;
                if (newline_count > num_lines) {
                    pos += i + 1;  // position after this newline
                    goto FOUND;    // break out of both loops
                }
            }
        }
    }

FOUND:
    // Now print from 'pos' to end of file
    if (lseek(fd, pos, SEEK_SET) == -1) {
        perror("lseek");
        close(fd);
        exit(EXIT_FAILURE);
    }

    while ((i = read(fd, buffer, BUF_SIZE)) > 0) {
        if (write(STDOUT_FILENO, buffer, i) != i) {
            perror("write");
            close(fd);
            exit(EXIT_FAILURE);
        }
    }

    if (i == -1) {
        perror("read");
    }

    close(fd);
}

// Main driver function
int main(int argc, char *argv[]) {
    if (argc < 2 || argc > 4) {
        fprintf(stderr, "Usage: %s [-n num] file\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int num_lines = 10;  // default
    const char *filename;

    if (argc == 2) {
        filename = argv[1];
    } else if (argc == 4 && strcmp(argv[1], "-n") == 0) {
        num_lines = atoi(argv[2]);
        filename = argv[3];
    } else {
        fprintf(stderr, "Usage: %s [-n num] file\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    tail(filename, num_lines);

    return 0;
}

