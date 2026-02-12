#include <signal.h>
#include <mqueue.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

#define NOTIFY_SIG SIGUSR1

int main(int argc, char *argv[])
{
	mqd_t mqd;
	struct mq_attr attr;
	void *buffer;
	sigset_t blockMask;
	struct sigevent sev;
	siginfo_t sigInfo;
	ssize_t numRead;

	if (argc != 2 || strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s mq-name\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	mqd = mq_open(argv[1], O_RDONLY | O_NONBLOCK);
	if (mqd == (mqd_t) -1)
	{
		perror("mq_open");
		exit(EXIT_FAILURE);
	}
	
	if (mq_getattr(mqd, &attr) == -1)
	{
		perror("mq_getattr");
		exit(EXIT_FAILURE);
	}

	buffer = malloc(attr.mq_msgsize);
	if (buffer == NULL)
	{
		perror("malloc");
		exit(EXIT_FAILURE);
	}

	sigemptyset(&blockMask);
	sigaddset(&blockMask, NOTIFY_SIG);

	if (sigprocmask(SIG_BLOCK, &blockMask, NULL) == -1)
	{
		perror("sigprocmask");
		exit(EXIT_FAILURE);
	}

	sev.sigev_notify = SIGEV_SIGNAL;
	sev.sigev_signo = NOTIFY_SIG;
	sev.sigev_value.sival_int = mqd; //store mqd in signal payload (ANSWER TO QUESTION)
	
	if (mq_notify(mqd, &sev) == -1)
	{
		perror("mq_notify");
		exit(EXIT_FAILURE);
	}

	printf("Checking for existing messages...\n");
	while((numRead = mq_receive(mqd, buffer, attr.mq_msgsize, NULL)) > 0)
	{
		printf("Existing message: %ld bytes\n", (long) numRead);
	}

	if (errno != EAGAIN)
	{
		perror("mq_receive");
		exit(EXIT_FAILURE);
	}

	printf("Waiting for new messages...\n");
	
	//main loop: wait for notifications and read messages
	for (;;)
	{
		//wait for NOTIFY_SIG (blocked signal) to arrive
		//sigwaitinfo() blocks/waits until signal is received
		if (sigwaitinfo(&blockMask, &sigInfo) == -1)
		{
			perror("sigwaitinfo");
			exit(EXIT_FAILURE);
		}

		printf("=== Signal Information ===\n");
		printf("si_signo: %d (signal number)\n", sigInfo.si_signo);
		printf("si_code: %d (signal code)\n", sigInfo.si_code);
		printf("si_value.sival_int: %d (our mqd!)\n", sigInfo.si_value.sival_int);
		printf("si_pid: %d (sending process PID)\n", sigInfo.si_pid);
		printf("si_uid: %d (sending process UID)\n", sigInfo.si_uid);
		printf("==============================\n");

		//re-register for next notification (mq_notify is one-shot!)
		//Use the mqd we stored in sigInfo or the original mqd variable
		if (mq_notify(mqd, &sev) == -1)
		{
			perror("mq_notify");
			exit(EXIT_FAILURE);
		}
		
		//read all msgs currently in the queue (NON-BLOCKING)
		while ((numRead = mq_receive(mqd, buffer, attr.mq_msgsize, NULL)) >= 0)
		{
			printf("Read %ld bytes\n", (long) numRead);
			fwrite(buffer, 1, numRead, stdout);
			printf("\n");
		}

		if (errno != EAGAIN)
		{
			perror("mq_receive");
			exit(EXIT_FAILURE);
		}

		//loop back to sigwaitinfo() to wait for next notification 
	}

	//never reached
	free(buffer);
	mq_close(mqd);
	return 0;
}
		



