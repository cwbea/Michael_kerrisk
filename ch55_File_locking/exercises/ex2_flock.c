#include <sys/file.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

int main(void)
{
	int fd1, fd2;
	pid_t pid;

	fd1 = open("lockfile1.txt", O_RDWR | O_CREAT, 0666);
	if (fd1 == -1)
	{
		perror("Failed to open lockfile1.txt");
		exit(EXIT_FAILURE);
	}

	fd2 = open("lockfile2.txt", O_RDWR | O_CREAT, 0666);
	if (fd2 == -1)
	{
		perror("Failed to open lockfile2.txt");
		exit(EXIT_FAILURE);
	}

	printf("Created two test files: lockfile1.txt and lockfile2.txt\n");

	pid = fork();

	if (pid == -1)
	{
		perror("fork failed");
		exit(EXIT_FAILURE);
	}

	if (pid == 0)
	{
		printf("[CHILD %d] Attempting to lock file2...\n", getpid());

		if (flock(fd2, LOCK_EX) == -1)
		{
			perror("[CHILD] flock on file2 failed");
			exit(EXIT_FAILURE);
		}

		printf("[CHILD %d] successfully locked file2\n", getpid());
		//give the parent time to lock file1
		//increases chances of a deadlock
		sleep(2);

		printf("[CHILD %d] Now attemtping to lock file1...\n", getpid());
		if (flock(fd1, LOCK_EX) == -1)
		{
			perror("[CHILD] flock on file1 failed");
			exit(EXIT_FAILURE);
		}

		printf("[CHILD %d] successfully locked file1\n", getpid());
		printf("[CHILD %d] holding both locks... press ctrl+c to exit\n", getpid());

		//keep locks held
		sleep(10);

	}
	else
	{
		printf("[PARENT %d] Attempting to lock file1...\n", getpid());
		if (flock(fd1, LOCK_EX) == -1)
		{
			perror("[PARENT] flock on file1 failed");
			exit(EXIT_FAILURE);
		}

		//briefly give the child time to lock file2
		//increases chances of deadlock
		sleep(2);

		printf("[PARENT %d] Now attempting to lock file2...\n", getpid());
		//blocks if child has already locked file 2
		if (flock(fd2, LOCK_EX) == -1)
		{
			perror("[PARENT %d] flock on file2 failed");
			exit(EXIT_FAILURE);
		}

		printf("[PARENT %d] successfully locked file2\n", getpid());
		printf("[PARENT %d] holding both locks... press ctrl+c to exit\n", getpid());

		//keep locks held
		sleep(10);
		
		printf("\n=== TEST RESULTS ===\n");
		printf("If you see this message, both processes acquired both locks.\n");
		printf("This memans flock() does not detect deadlock.\n");
		printf("If the program hangs forever and never prints this.\n");
		printf("It confirms flock() does NOT detect or prevent deadlock.\n");
	}

	close(fd1);
	close(fd2);

	exit(EXIT_SUCCESS);
}



	


