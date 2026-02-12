#include <stdio.h>
#include <stdlib.h>
#include <mqueue.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <string.h>
#include <sys/time.h>

int main(int argc, char *argv[])
{
	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s <numBlocks> <blockSize>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	int numBlocks = atoi(argv[1]);
	int blockSize = atoi(argv[2]);

	if (numBlocks <= 0 || blockSize <= 0)
	{
		fprintf(stderr, "Both arguments must be positive integers.\n");
		exit(EXIT_FAILURE);
	}
	
	//posix msg queue name
	const char *mqName = "/bandwidth_mq";

	//remove queue if it already exists
	mq_unlink(mqName);

	//set msg queue attr.
	struct mq_attr attr;
	attr.mq_flags = 0;
	attr.mq_maxmsg = 10;
	attr.mq_msgsize = blockSize;
	attr.mq_curmsgs = 0;

	//create the msg queue
	mqd_t mqd = mq_open(mqName, O_CREAT | O_RDWR, 0666, &attr);
	if (mqd == (mqd_t)-1)
	{
		perror("mq_open");
		exit(EXIT_FAILURE);
	}

	//Allocate buffer for data
	char *buffer = malloc(blockSize);
	memset(buffer, 'A', blockSize);

	pid_t pid = fork();
	
	if (pid == 0)
	{
		usleep(100000); //0.1 seconds
		for (int i = 0; i < numBlocks; i++)
		{
			if (mq_send(mqd, buffer, blockSize, 0) == -1)
			{
				perror("mq_send");
				exit(EXIT_FAILURE);
			}
		}

		exit(0);
	}
	else
	{
		struct timeval start, end;
		gettimeofday(&start, NULL);

		for (int i = 0; i < numBlocks; i++)
		{
			if (mq_receive(mqd, buffer, blockSize, NULL) == -1)
			{
				perror("mq_receive");
				exit(EXIT_FAILURE);
			}
		}

		gettimeofday(&end, NULL);

		double elapsed = (end.tv_sec - start.tv_sec) +
			         (end.tv_usec - start.tv_usec) / 1e6;

		double totalBytes = (double) numBlocks * blockSize;
		double bandwidth = totalBytes / elapsed;

		printf("Time taken: %.6f seconds\n", elapsed);
		printf("Bandwidth %.2f bytes/second\n", bandwidth);
	}

	free(buffer);
	mq_close(mqd);
	mq_unlink(mqName);

	return 0;
}
		
