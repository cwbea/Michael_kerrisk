#include <pthread.h>
#include <mqueue.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <signal.h>
#include <string.h>
#include <time.h>
#include "tlpi_hdr.h"

static void notifySetup(mqd_t *mqdp);

//runs in a NEW THREAD when a msg arrives
static void threadFunc(union sigval sv)
{
	ssize_t numRead;
	mqd_t *mqdp;
	void *buffer;
	struct mq_attr attr;

	//extract queue descriptor passed from notifySetup()
	mqdp = sv.sival_ptr;

	//get queue attr. to find out max msg size
	if (mq_getattr(*mqdp, &attr) == -1)
		errExit("mq_getattr");

	//allocate buffer large enough to hold any msg from the queue
	buffer = malloc(attr.mq_msgsize);
	if (buffer == NULL)
		errExit("malloc");

	//re-register for the next notification (CRITICAL)
	notifySetup(mqdp);

	//drain all msgs from the queue (loop until empty)
	while ((numRead = mq_receive(*mqdp, buffer, attr.mq_msgsize, NULL)) >= 0)
	{
		time_t now = time(NULL);
		char timebuf[64];
		strftime(timebuf, sizeof(timebuf), "%H:%M:%S", localtime(&now));

		printf("[%s] Message received (%ld bytes): \"%s\"\n",
			timebuf, 		//timestamp
			(long) numRead, 	//size
			(char *) buffer);	//content
	}

	//check why the loop exited
	if (errno != EAGAIN) //if it's not empty queue
		errExit("mq_receive"); //then it's a real error

	//clean up and exit
	free(buffer);
	pthread_exit(NULL);
}

static void notifySetup(mqd_t *mqdp)
{
	//notification event structure
	struct sigevent sev; 

	//configure for THREAD-based notification
	sev.sigev_notify = SIGEV_THREAD;

	//specify which function to call when notification fires
	sev.sigev_notify_function = threadFunc;

	//thread attributes (default here)
	sev.sigev_notify_attributes = NULL;

	//data to pass to threadFunc() - our queue descriptor
	sev.sigev_value.sival_ptr = mqdp;

	//register the notification with the msg queue
	if (mq_notify(*mqdp, &sev) == -1)
		errExit("mq_notify");
}

int main(int argc, char *argv[])
{
	mqd_t mqd;

	if (argc != 2 || strcmp(argv[1], "--help") == 0)
		usageErr("%s mq-name\n", argv[0]);

	mqd = mq_open(argv[1], O_RDONLY | O_NONBLOCK);
	if (mqd == (mqd_t) -1)
		errExit("mq_open");

	//register for first notification
	notifySetup(&mqd);

	//wait forever (notifications handled by threads)
	pause();
}
	

	






