#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <string.h>

int main(int argc, char *argv[])
{
	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s <num_blocks> <block_size>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	int num_blocks = atoi(argv[1]);
	int block_size = atoi(argv[2]);
	int pipefd[2];

	//create pipe
	if (pipe(pipefd) == -1)
	{
		perror("pipe");
		exit(EXIT_FAILURE);
	}


	pid_t pid = fork(); 
	
	if (pid < 0)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}

	if (pid == 0)
	{
		close(pipefd[0]);
		
		char *block = malloc(block_size);
		if (!block)
		{
			perror("malloc");
			exit(EXIT_FAILURE);
		}

		memset(block, 'A', block_size); //fill block with dummy data

		for (int i = 0; i < num_blocks; i++)
		{
			if (write(pipefd[1], block, block_size) != block_size)
			{
				perror("write");
				exit(EXIT_FAILURE);
			}
		}

		close(pipefd[1]); //finished writing
		free(block);
		exit(EXIT_SUCCESS);
	}
	else
	{
		close(pipefd[1]);
		
		char *buffer = malloc(block_size);
		if (!buffer)
		{
			perror("malloc");
			exit(EXIT_FAILURE);
		}

		struct timeval start, end;
		gettimeofday(&start, NULL); //record start time
	
		ssize_t bytes_read;
		long total_bytes = 0;

		while ((bytes_read = read(pipefd[0], buffer, block_size)) > 0)
		{
			total_bytes += bytes_read;
		}

		gettimeofday(&end, NULL); //record end time
		

		double elapsed = (end.tv_sec - start.tv_sec) + 
			(end.tv_usec - start.tv_usec) / 1e6;

		double bandwidth = total_bytes / elapsed;

		printf("Transferred %ld bytes in %.6f seconds\n", total_bytes, elapsed);

		printf("Bandwidth: %.2f bytes/sec (%.2f MB/sec)\n",
			bandwidth, bandwidth / (1024 * 1024));

		free(buffer);
		close(pipefd[0]);
	}

	exit(EXIT_SUCCESS);
}


