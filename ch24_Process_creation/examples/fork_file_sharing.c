#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/types.h>

int main(void)
{
	int fileDescriptor;
	int fileFlags;
	char fileTemplate[] = "/tmp/testXXXXXX";

	setbuf(stdout, NULL);

	fileDescriptor = mkstemp(fileTemplate);
	if (fileDescriptor == -1)
	{
		perror("mkstemp error");
		exit(EXIT_FAILURE);
	}

	printf("File offset before fork(): %lld\n",
			(long long) lseek(fileDescriptor, 0, SEEK_CUR));

	fileFlags = fcntl(fileDescriptor, F_GETFL);
	if (fileFlags == -1)
	{
		perror("fcntl - F_GETFL error");
		exit(EXIT_FAILURE);
	}

	printf("O_APPEND flag before fork() is: %s\n",
			(fileFlags & O_APPEND) ? "on" : "off");

	switch (fork())
	{
		case -1:
			perror("fork error");
			exit(EXIT_FAILURE);

		case 0:
			if (lseek(fileDescriptor, 1000, SEEK_SET) == -1)
			{
				perror("lseek error in child");
				exit(EXIT_FAILURE);
			}

			fileFlags = fcntl(fileDescriptor, F_GETFL);
			if (fileFlags == -1)
			{
				perror("fcntl -F_GETFL error in child");
				exit(EXIT_FAILURE);
			}

			fileFlags |= O_APPEND;

			if (fcntl(fileDescriptor, F_SETFL, fileFlags) == -1)
			{
				perror("fcntl - F_SETFL error in child");
				exit(EXIT_FAILURE);
			}

			_exit(EXIT_SUCCESS);

		default:

			if (wait(NULL) == -1)
			{
				perror("wait error");
				exit(EXIT_FAILURE);
			}

			printf("Child has exited\n");

			printf("File offset in parent: %lld\n",
					(long long) lseek(fileDescriptor, 0, SEEK_CUR));

			fileFlags = fcntl(fileDescriptor, F_GETFL);
			if (fileFlags == -1)
			{
				perror("fcntl - F_GETFL error in parent");
				exit(EXIT_FAILURE);
			}

			printf("O_APPEND flag in parent is: %s\n",
					(fileFlags & O_APPEND) ? "on" : "off");

			exit(EXIT_SUCCESS);
	}
}
			

