#include <sys/signalfd.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argumentCount, char *argumentValues[])
{
	sigset_t signalMask;
	int signalFileDescriptor;
	int argIndex;
	struct signalfd_siginfo signalInfo;
	ssize_t bytesRead;

	if (argumentCount < 2 || strcmp(argumentValues[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s signal-number...\n", argumentValues[0]);
		exit(EXIT_FAILURE);
	}


	printf("%s: PID = %ld\n", argumentValues[0], (long)getpid());

	sigemptyset(&signalMask);
	for (argIndex = 1; argIndex < argumentCount; argIndex++)
	{
		sigaddset(&signalMask, atoi(argumentValues[argIndex]));
	}
	
	if (sigprocmask(SIG_BLOCK, &signalMask, NULL) == -1)
	{
		perror("sigprocmask");
		exit(EXIT_FAILURE);
	}

	signalFileDescriptor = signalfd(-1, &signalMask, 0);
	if (signalFileDescriptor == -1)
	{
		perror("signalfd");
		exit(EXIT_FAILURE);
	}

	for (;;)
	{
		bytesRead = read(signalFileDescriptor, &signalInfo, sizeof(struct signalfd_siginfo));
		if (bytesRead != sizeof(struct signalfd_siginfo))
		{
			perror("read");
			exit(EXIT_FAILURE);
		}

		printf("%s: got signal %d", argumentValues[0], signalInfo.ssi_signo);

		if (signalInfo.ssi_code == SI_QUEUE)
		{
			printf("; sender PID = %d; ", signalInfo.ssi_pid);
			printf("sent value = %d", signalInfo.ssi_int);
		}

		printf("\n");
	}
}

