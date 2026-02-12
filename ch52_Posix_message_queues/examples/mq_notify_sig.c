#include <signal.h>
#include <mqueue.h>
#include <fcntl.h>
#include "tlpi_hdr.h"

#define NOTIFY_SIG SIGUSR1

static void handler(int sig)
{
	(void) sig;
	//just interrupt sigsuspend()
}


int main(int argc, char *argv[])
{
	struct sigevent sev;
	mqd_t mqd;
	struct mq_attr attr;
	void *buffer;
	ssize_t numRead;
	sigset_t blockMask, emptyMask;
	struct sigaction sa;

	if (argc != 2 || strcmp(argv[1], "--help") == 0)
		usageErr("%s mq-name\n", argv[0]);

	//open the message queue in read-only, non-blocking mode
	mqd = mq_open(argv[1], O_RDONLY | O_NONBLOCK);
	if (mqd == (mqd_t) -1)
		errExit("mq_open");

	//get queue attributes
	if (mq_getattr(mqd, &attr) == -1)
		errExit("mq_getattr");

	//allocate buffer for reading messages
	buffer = malloc(attr.mq_msgsize);
	if (buffer == NULL)
		errExit("malloc");

	//block the NOTIFY_SIG signal
	sigemptyset(&blockMask);
	sigaddset(&blockMask, NOTIFY_SIG);
	if (sigprocmask(SIG_BLOCK, &blockMask, NULL) == -1)
		errExit("sigprocmask");

	//set up the signal handler
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = handler;
	if (sigaction(NOTIFY_SIG, &sa, NULL) == -1)
	       errExit("sigaction");

	//set up notification
	sev.sigev_notify = SIGEV_SIGNAL;
	sev.sigev_signo = NOTIFY_SIG;
	if (mq_notify(mqd, &sev) == -1)
		errExit("mq_notify");

	sigemptyset(&emptyMask);

	for (;;)
	{
		sigsuspend(&emptyMask); //wait for the notification signal

		//re-register for notification
		//so program is notified of future messages
		if (mq_notify(mqd, &sev) == -1)
			errExit("mq_notify");
		
		//read messages from queue
		while((numRead = mq_receive(mqd, buffer, attr.mq_msgsize, NULL)) >= 0)
			printf("Read %ld bytes\n", (long) numRead);

		//handle unexpected errors
		if (errno != EAGAIN)
			errExit("mq_receive");
	}
}









		



