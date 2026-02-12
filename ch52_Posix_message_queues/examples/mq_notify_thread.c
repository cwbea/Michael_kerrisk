#include <pthread.h>
#include <mqueue.h>
#include <signal.h>
#include "tlpi_hdr.h"


static void notifySetup(mqd_t *mdqp);

//thread notification function
static void threadFunc(union sigval sv)
{
	ssize_t numRead;
	mqd_t *mqdp;
	void *buffer;
	struct mq_attr attr;

	mqdp = sv.sival_ptr; //get msg queue pointer from the signal value
	
	//get the msg queue attributes
	if (mq_getattr(*mqdp, &attr) == -1)
		errExit("mq_getattr");

	//allocate buffer for the message
	buffer = malloc(attr.mq_msgsize);
	if (buffer == NULL)
		errExit("malloc");

	//setup notification again
	notifySetup(mqdp); 

	//read msgs from the queue until no more are available
	while ((numRead = mq_receive(*mqdp, buffer, attr.mq_msgsize, NULL)) >= 0)
		printf("Read %ld bytes\n", (long) numRead);

	//handle "the queue is empty" case
	if (errno != EAGAIN)
		errExit("mq_receive");

	free(buffer);
	pthread_exit(NULL);
}



//set up notification
static void notifySetup(mqd_t *mqdp)
{
	struct sigevent sev;

	//configure the notification attributes
	sev.sigev_notify = SIGEV_THREAD; //notify via threads
	sev.sigev_notify_function = threadFunc; //threadfunc will process msgs from the queue
	sev.sigev_notify_attributes = NULL; //default
	sev.sigev_value.sival_ptr = mqdp; //pass msg pointer as arg to the thread func 

	//set up the notification for the message queue
	if (mq_notify(*mqdp, &sev) == -1)
		errExit("mq_notify");
}


int main(int argc, char *argv[])
{
	//declare a msg queue descriptor
	mqd_t mqd;

	//check if program is run with the correct args
	if (argc != 2 || strcmp(argv[1], "--help") == 0)
		usageErr("%s mq-name\n", argv[0]);

	//open the message queue in read-only and non-blocking mode
	mqd = mq_open(argv[1], O_RDONLY | O_NONBLOCK);
	if (mqd == (mqd_t) -1)
		errExit("mq_open");

	//setup the notifications for the msg queue
	notifySetup(&mqd);

	//wait for notification for the msg queue
	//this will block the main thread until a signal arrives
	pause();
}






