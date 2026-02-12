#include <stdio.h>
#include <sys/uio.h>   // for struct iovec and readv()
#include <unistd.h>    // for readv(), write(), close()
#include <fcntl.h>     // for open()

int main() {
    // Open the file in read-only mode
    int fd = open("example.txt", O_RDONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    // Define two buffers
    char buf1[5];   // first buffer (size 5)
    char buf2[10];  // second buffer (size 10)

    // Define the iovec structures pointing to those buffers
    struct iovec iov[2];
    iov[0].iov_base = buf1;       // buffer 1 starting address
    iov[0].iov_len  = sizeof(buf1); // buffer 1 size (5 bytes)
    iov[1].iov_base = buf2;       // buffer 2 starting address
    iov[1].iov_len  = sizeof(buf2); // buffer 2 size (10 bytes)

    // Perform scatter read
    ssize_t n = readv(fd, iov, 2);

    if (n == -1) {
        perror("readv");
        close(fd);
        return 1;
    }

    printf("Total bytes read: %zd\n", n);

    // Add null terminators so we can safely print as strings
    buf1[sizeof(buf1)-1] = '\0';
    buf2[sizeof(buf2)-1] = '\0';

    printf("Buffer 1: \"%s\"\n", buf1);
    printf("Buffer 2: \"%s\"\n", buf2);

    close(fd);
    return 0;
}

