#ifndef EX1_READ_LINE_H
#define EX1_READ_LINE_H

#include <unistd.h>
#include <errno.h>
#include <sys/types.h>

#define RL_BUFSIZE 1024		//size of internal buffer for efficient reading

struct rlbuf
{
	int fd;			//file descriptor to read from
	char buf[RL_BUFSIZE];   //internal buffer to store read data
	ssize_t buflen;		//number of bytes in buffer are valid (filled from last read)
	ssize_t next;		//index in buf of the next byte to read out
};

//initializes the rlbuf struct for buffered line reading from the given fd
void readLineBufInit(int fd, struct rlbuf *rl);


//reads a single line (up to newline or outSize-1 characters from the rl buf
//returns the number of bytes placed in out (not including the '\0'),
//0 on EOF, or -1 on error. The output string is always null-terminated
//if outSize > 0
ssize_t readLineBuf(struct rlbuf *rl, char *out, size_t outSize);

#endif //EXI_READ_LINE_H


