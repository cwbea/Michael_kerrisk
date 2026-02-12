#include "ex6_binsem.h"
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

static int fd = -1; //keep fifo open for single-process testing

int binsem_init(const char *fifo_path, int initial_value)
{
	//create the fifo (named pipe)
	if (mkfifo(fifo_path, 0666) == -1)
	{
		perror("mkfifo");
		return -1;
	}

	//open the fifo for writing
	fd = open(fifo_path, O_RDWR);
	if (fd == -1)
	{
		perror("open");
		unlink(fifo_path);
		return -1;
	}

	//if initial_value == 1, write one token (e.g., 'T') into the pipe
	if (initial_value == 1)
	{
		char token = 'T';
		if (write(fd, &token, 1) != 1)
		{
			perror("write");
			close(fd);
			unlink(fifo_path);
			return -1;
		}
	}

	return 0;
}

int binsem_reserve(const char *fifo_path)
{
	//open fifo for reading (blocks until a writerr exists)
	int fd = open(fifo_path, O_RDWR);
	if (fd == -1)
	{
		perror("open");
		return -1;
	}

	char token;
	//read one byte (this blocks until a token is available)
	ssize_t n = read(fd, &token, 1);
	close(fd);

	if (n == -1)
	{
		perror("read");
		return -1;
	}

	else if (n == 0)
	{
		//no token - but fifo empty (should not happen normally)
		fprintf(stderr, "Semaphore empty (unexpected)\n");
		return -1;
	}

	return 0;
}


int binsem_tryreserve(const char *fifo_path)
{
	//open FIFO for reading in non-blocking mode
	int fd = open(fifo_path, O_RDWR | O_NONBLOCK);
	if (fd == -1)
	{
		perror("open");
		return -1;
	}

	char token;
	ssize_t n = read(fd, &token, 1);
	close(fd);

	if (n == -1)
	{
		//EAGAIN -> no data available
		perror("read");
		return 1;
	}

	else if (n == 0)
	{
		//empty fifo
		return 1;
	}

	return 0;
}


int binsem_release(const char *fifo_path)
{
	//open fifo for writing (would block until a reader exists)
	int fd = open(fifo_path, O_RDWR);
	if (fd == -1)
	{
		perror("open");
		return -1;
	}

	char token = 'T';
	//write one token into the fifo
	ssize_t n = write(fd, &token, 1);
	close(fd);

	if (n != 1)
	{
		perror("write");
		return -1;
	}

	return 0;
}


int binsem_destroy(const char *fifo_path)
{
	if (fd != -1)
		close(fd);

	if (unlink(fifo_path) == -1)
	{
		perror("unlink");
		return -1;
	}

	return 0;
}


