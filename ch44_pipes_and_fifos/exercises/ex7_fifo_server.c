#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>
#include <string.h>

#define SERVER_FIFO "server_fifo"
#define BUFFER_SIZE 100

int main() {
    // Create server FIFO if it doesn't exist
    umask(0);
    if (mkfifo(SERVER_FIFO, 0666) == -1 && errno != EEXIST) {
        perror("mkfifo");
        exit(EXIT_FAILURE);
    }

    // Open FIFO for reading in nonblocking mode
    int server_fd = open(SERVER_FIFO, O_RDONLY | O_NONBLOCK);
    if (server_fd == -1) {
        perror("open server fifo");
        exit(EXIT_FAILURE);
    }
    printf("Server FIFO opened in nonblocking read mode.\n");

    char buffer[BUFFER_SIZE];
    ssize_t nbytes;

    // Loop to read data (simulate waiting for client)
    while (1) {
        nbytes = read(server_fd, buffer, BUFFER_SIZE-1);
        if (nbytes == -1) {
            if (errno == EAGAIN) {
                printf("No data available yet (nonblocking).\n");
            } else {
                perror("read");
                break;
            }
        } else if (nbytes == 0) {
            printf("No writers; read returned EOF.\n");
        } else {
            buffer[nbytes] = '\0';
            printf("Read %zd bytes: %s", nbytes, buffer);
        }
        sleep(1); // wait before trying again
    }

    // Close FIFO (this line is now reachable)
    close(server_fd);

    // Remove FIFO when you exit the server manually
    if (unlink(SERVER_FIFO) == -1) {
        perror("unlink");
    } else {
        printf("Server FIFO removed from filesystem.\n");
    }

    return 0;
}



