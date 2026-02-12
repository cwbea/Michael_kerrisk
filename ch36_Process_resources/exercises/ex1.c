#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/resource.h>
#include <errno.h>
#include <string.h>

int main(void)
{
	pid_t pid = fork();
	if (pid == -1)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}

	if (pid == 0)
	{
		//child burn cpu time
		long i;
		for (i = 0; i < 1000000000; i++)
		{
			; //do nothing, just burn cycles
		}

		_exit(0);
	}

	else
	{
		printf("Parent: created child pid=%d\n", (int)pid);
		struct rusage ru;

		if (getrusage(RUSAGE_CHILDREN, &ru) == -1)
		{
			perror("getrusage before wait");
			exit(EXIT_FAILURE);
		}

		printf("Before wait: user CPU = %ld.%06ld sec, "
				"system CPU = %ld.%06ld sec\n",
			       (long) ru.ru_utime.tv_sec, (long) ru.ru_utime.tv_usec,
			       (long) ru.ru_stime.tv_sec, (long) ru.ru_stime.tv_usec);
	

		int status;
		if (wait(&status) == -1)
		{
			perror("wait");
			exit(EXIT_FAILURE);
		}

		printf("Parent: waited for child, exit status=%d\n", 
				WEXITSTATUS(status));

		if (getrusage(RUSAGE_CHILDREN, &ru) == -1)
		{
			perror("getrusage after wait");
			exit(EXIT_FAILURE);
		}

		printf("After wait: user CPU = %ld.%06ld sec, "
				"system CPU = %ld.%06ld sec\n",
				(long) ru.ru_utime.tv_sec, (long) ru.ru_utime.tv_usec,				      (long) ru.ru_stime.tv_sec, 
				(long) ru.ru_stime.tv_usec);

	}

	return 0;
}
				


