#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <signal.h>
#include <errno.h>

volatile sig_atomic_t got_sig = 0;

void sigxfsz_handler(int sig)
{
	(void) sig;

	got_sig = 1;
}

int main(void)
{
	struct rlimit lim;

	if (signal(SIGXFSZ, sigxfsz_handler) == SIG_ERR)
	{
		perror("signal");
		exit(EXIT_FAILURE);
	}

	lim.rlim_cur = 1024;
	lim.rlim_max = RLIM_INFINITY;

	if (setrlimit(RLIMIT_FSIZE, &lim) == -1)
	{
		perror("setrlimit");
		exit(EXIT_FAILURE);
	}

	printf("Soft file size limit set to 1KB.\n");

	int fd = open("testfile.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd == -1)
	{
		perror("open");
		exit(EXIT_FAILURE);
	}

	char buffer[256];
	memset(buffer, 'A', sizeof(buffer));

	size_t total_written = 0;

	for (int i = 0; i < 10; i++)  //writing 10 chunks
	{
		ssize_t written = write(fd, buffer, sizeof(buffer));
		if (written == -1)
		{
			if  (errno == EFBIG)
			{
				printf("Write failed: EFBIG (file too large) reached "					      "!\n");
			}
			else
			{
				perror("write failed"); //other write errors
			}
			break;
		}

		total_written += written;
		printf("Chunk %d: wrote %zd bytes (total %zu)\n", i + 1, written,
				total_written);

		if (got_sig)
		{
			printf("Caught SIGXFSZ after chunk %d: "
				"file size limit exceeded!\n", i + 1);
			
			break;
		}
	}

	close(fd);
	printf("File closed. Total bytes written: %zu\n", total_written);

	return 0;
}


				
