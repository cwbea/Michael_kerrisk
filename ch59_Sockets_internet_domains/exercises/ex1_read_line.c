#include "ex1_read_line.h"

void readLineBufInit(int fd, struct rlbuf *rl)
{
	rl->fd = fd;
	rl->buflen = 0;
	rl->next = 0;
}

ssize_t readLineBuf(struct rlbuf *rl, char *out, size_t outSize)
{
	size_t total = 0;	//total bytes written to output buffer
	ssize_t nread;		//result of read call: 0, -1 or positive

	//if requested output buffer has no space, return error
	if (outSize == 0)	
		return -1;

	for (;;)
	{
		//refill buffer if empty
		if (rl->next >= rl->buflen)
		{
			nread = read(rl->fd, rl->buf, RL_BUFSIZE);

			if (nread == -1)
			{
				if (errno == EINTR)
					continue; //if error was an interrupt,restart reading
				return -1;
			}

			if (nread == 0)
			{
				if (total == 0)
					return 0; //no bytes yet, signal EOF
				break;	//some bytes already copied, process them
			}

			rl->buflen = nread;
			
			//reset next byte position to start of newly filled buffer (rl->buf)
			rl->next = 0;
		}

		//read characters one by one from internal buffer
		char c = rl->buf[rl->next++];

		//copy character into output buffer: extra ch's are silently discarded
		//leave space for '\0'
		if (total < outSize - 1)
			out[total++] = c;

		//stop reading once full line is complete
		if (c == '\n')
			break;
	}

	//null terminate string
	out[total] = '\0';

	return total;
}









