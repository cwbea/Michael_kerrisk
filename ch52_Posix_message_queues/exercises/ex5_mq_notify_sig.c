#include <signal.h>
#include <mqueue.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define NOTIFY_SIG SIGUSR1

static int notification_count = 0;

//signal handler - wakes up sigsuspend() when notification arrives
static void handler(int sig)
{
	(void) sig;
	//empty handler - just interrupts sigsuspend() to process messages
}

int main(int argc, char *argv[])
{
	struct sigevent sev; //notification configuration
	mqd_t mqd;
	struct mq_attr attr;
	void *buffer;    //buffer to store received msgs
	ssize_t numRead; //bytes read from queue
	sigset_t blockMask, emptyMask; //signal masks for blocking/unblocking
	struct sigaction sa;  //signal action configuration

	if (argc != 2 || strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s mq-name\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	//we open queue in non blocking mode, because it allows mq_receive()
	//return immediately with EAGAIN error when no msgs are available
	//this lets us read all avail. msgs in a loop and then go back to
	//waiting for notification signal
	mqd = mq_open(argv[1], O_RDONLY | O_NONBLOCK);
	if (mqd == (mqd_t)-1)
	{
		perror("mq_open");
		exit(EXIT_FAILURE);
	}

	if (mq_getattr(mqd, &attr) == -1)
	{
		perror("mq_getattr");
		exit(EXIT_FAILURE);
	}

	//allocate buffer large enough for queue msgs
	buffer = malloc(attr.mq_msgsize);
	if (buffer == NULL)
	{
		perror("malloc");
		exit(EXIT_FAILURE);
	}

	//use sigprocmask() to block NOTIFY_SIG initially so we control
	//when it's received or so it doesn't interrupt us at wrong times
	sigemptyset(&blockMask);
	sigaddset(&blockMask, NOTIFY_SIG);
	if (sigprocmask(SIG_BLOCK, &blockMask, NULL) == -1)
	{
		perror("sigprocmask");
		exit(EXIT_FAILURE);
	}

	//register our (empty) signal handler for NOTIFY_SIG
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = handler;
	if (sigaction(NOTIFY_SIG, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

	//configure notification: send NOTIFY_SIG when msg arrives
	sev.sigev_notify = SIGEV_SIGNAL;
	sev.sigev_signo = NOTIFY_SIG;

	//register for notification (this happens only once - key modification)
	if (mq_notify(mqd, &sev) == -1)
	{
		perror("mq_notify");
		exit(EXIT_FAILURE);
	}

	printf("Waiting for messages on queue '%s'...\n", argv[1]);
	printf("(Notification will occur ONLY ONCE to demonstrate one-time behavior)\n\n");

	//prepare empty signal mask for sigsuspend (unblocks all signals)
	sigemptyset(&emptyMask);

	for (;;)
	{
		//wait for notification signal (blocks until NOTIFY_SIG arrives)
		printf("Waiting for notification signal...\n");
		sigsuspend(&emptyMask);

		notification_count++;
		printf("Notification #%d received! Reading messages...\n", notification_count );

		//KEY MODIFICATION: mq_notify() not called here
		//original code had: mq_notify(mqd, &sev) here to re-register
		//without it, we only get ONE notification ever

		//read all available msgs from queue
		while ((numRead = mq_receive(mqd, buffer, attr.mq_msgsize, NULL)) >= 0)
		{
			printf("Read %ld bytes\n", (long) numRead);
		}

		//check if loop ended due to unexpected "no messages" error
		if (errno != EAGAIN)
		{
			perror("mq_receive");
			exit(EXIT_FAILURE);
		}

		printf("\nAll messages read. Back to waiting...\n");
		printf("(But notification won't occur again "
			"- demonstrating one-time behavior)\n\n");
	}

	//cleanup (unreachable)
	free(buffer);
	mq_close(mqd);
	return 0;
}

	







