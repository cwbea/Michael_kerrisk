#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#ifndef BUF_SIZ
#define BUF_SIZ 1024  //size of transfer buffer (can override with -D)
#endif

//shared buffer structure
struct shared_buffer
{
	int cnt;
	char buf[BUF_SIZ];
};

struct shared_buffer g_shared_buf;

//posix semaphores for synchronization
sem_t g_write_sem;
sem_t g_read_sem;

static void err_exit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

//thread function prototypes
void *writer_thread(void *arg)
{
	(void)arg; //notify compiler, this is unused
	
	int xfrs = 0;
	int bytes = 0;
 
	//main loop read from stdin and write to shared buffer
	for (;;)
	{
		//wait for permission to write (decrement g_write_sem)
		//writer is in use 
		if (sem_wait(&g_write_sem) == -1)
			err_exit("sem_wait: writer");

		//read data from stdin into shared buffer
		g_shared_buf.cnt = read(STDIN_FILENO, g_shared_buf.buf, BUF_SIZ);
		if (g_shared_buf.cnt == -1)
			err_exit("read");

		//signal reader that data is ready (increment g_read_sem)
		if (sem_post(&g_read_sem) == -1)
			err_exit("sem_post: writer");

		//check for EOF - cnt will be 0 when stdin is exhausted
		if (g_shared_buf.cnt == 0)
			break;

		xfrs++;
		bytes += g_shared_buf.cnt;
	}

	//wait for reader to finish - ensures reader has processed EOF
	if (sem_wait(&g_write_sem) == -1)
		err_exit("sem_wait: writer final");
 
	fprintf(stderr, "Writer sent %d bytes (%d xfrs)\n", bytes, xfrs);
	return NULL; //thread exits
}

void *reader_thread(void *arg)
{
	(void)arg;   //let the compiler know this is unused
	
	int xfrs = 0;
	int bytes = 0;

	for (;;)
	{
		//wait for permission to read (decrement g_read_sem)
		if (sem_wait(&g_read_sem) == -1)
			err_exit("sem_wait: reader");

		//check for EOF signal from writer
		//writer sent EOF, exit loop
		if (g_shared_buf.cnt == 0)
			break; 

		bytes += g_shared_buf.cnt;
		xfrs++;

		//write data from shared buffer to stdout
		if (write(STDOUT_FILENO, g_shared_buf.buf, g_shared_buf.cnt) != 
				g_shared_buf.cnt)
			err_exit("write: partial/failed write");

		//signal writer that buffer is free (increment g_write_sem)
		if (sem_post(&g_write_sem) == -1)
			err_exit("sem_post: reader");
	}

	//give writer one final turn so it knows we are done
	if (sem_post(&g_write_sem) == -1)
		err_exit("sem_post: reader final");

	fprintf(stderr, "Reader received %d bytes (%d xfrs)\n", bytes, xfrs);
	return NULL;
}
	

int main(int argc, char *argv[])
{
	(void)argc;
	(void)argv;


	pthread_t writer_tid, reader_tid;

	//initialise write semaphore to 1 (writer can start immediately)
	//0 shared between threads
	if (sem_init(&g_write_sem, 0, 1) == -1)
		err_exit("sem_init: g_write_sem");

	//initialise read semaphore to 0 (reader must wait)
	if (sem_init(&g_read_sem, 0, 0) == -1)
		err_exit("sem_init: g_read_sem");

	//create writer threads - reads from stdin
	if (pthread_create(&writer_tid, NULL, writer_thread, NULL) != 0)
		err_exit("pthread_create: writer");

	//create reader thread - writes to stdout
	if (pthread_create(&reader_tid, NULL, reader_thread, NULL) != 0)
		err_exit("pthread_create: reader");

	//wait for both threads to complete
	if (pthread_join(writer_tid, NULL) != 0)
		err_exit("pthread_join: writer");

	if (pthread_join(reader_tid, NULL) != 0)
		err_exit("pthread_join: reader");

	//cleanup: destroy semaphores
	sem_destroy(&g_write_sem);
	sem_destroy(&g_read_sem);

	return EXIT_SUCCESS;
}


