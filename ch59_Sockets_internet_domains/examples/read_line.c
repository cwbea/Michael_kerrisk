#include <unistd.h>
#include <errno.h>
#include "read_line.h"

ssize_t readLine(int fd, void *buffer, size_t n)
{
	ssize_t numRead;
	size_t totRead;
	char *buf;
	char ch;

	//check for invalid buffer size or NULL pointer
	if (n <= 0 || buffer == NULL)
	{
		errno = EINVAL;
		return -1;
	}

	buf = buffer;	//cast void* to char* so we can do pointer arithmetic
	totRead = 0;

	//infinite loop to read characters one at a time until newline or EOF
	for (;;)
	{
		//read one byte from file descriptor
		numRead = read(fd, &ch, 1);

		if (numRead == -1)
		{
			//restart read operation if interrupted by signal()
			if (errno == EINTR)
				continue;
			else
				return -1;
		}
		
		else if (numRead == 0)
		{
			if (totRead == 0)	//if no bytes have been read yet
				return 0;	//return 0 to indicate EOF with no data
			else
				break;		//some bytes were read, exit loop to return 
						//them
		}

		//read() successfully read 1 byte (numRead must be 1 here)
		else
		{
			//only store character if we havent filled buffer
			//(leave room for '\0')
			if (totRead < n - 1)
			{
				totRead++;	//increment total bytes read counter
				*buf++ = ch;	//store character in buffer and advance 
						//pointer
			}

			//if buffer is full (totRead >= n - 1) dicard excess characters
			
			//check if we've reached end of file
			if (ch == '\n')
				break;
		}
	}

	*buf = '\0';
	return totRead;
}




		


