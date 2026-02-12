#include <semaphore.h>
#include <pthread.h>
#include "tlpi_hdr.h"

static int glob = 0; //global counter shared by threads
static sem_t sem;    //unnamed semaphore to protect 'glob'

static void *threadFunc(void *arg)
{
	//case void ptr back to int ptr and dereference to get number of loops
	int loops = *((int *) arg); 
	
	int loc, j; //loc = local copy, j = loop counter

	for (j = 0; j < loops; j++)
	{
		if (sem_wait(&sem) == -1) //lock: decrement semaphore (wait if 0)
			errExit("sem_wait");

		loc = glob; //read global value
		loc++;     //increment local copy
		glob = loc; //write back to global

		if (sem_post(&sem) == -1)  //unlock: increment semaphore
			errExit("sem_post");
	}

	return NULL;
}

int main(int argc, char *argv[])
{
	pthread_t t1, t2; 
	int loops, s;   //s = status code

	//get no of loops from cmd-line (default 10000000)
	loops = (argc > 1) ? getInt(argv[1], GN_GT_0, "num-loops") : 10000000;

	//initialise unnamed semaphore with value 1 (unlocked state)
	//0 means shared btw threads (not processes)
	if (sem_init(&sem, 0, 1) == -1)
		errExit("sem_init");

	s = pthread_create(&t1, NULL, threadFunc, &loops);
	if (s != 0)
		errExitEN(s, "pthread_create");

	s = pthread_create(&t2, NULL, threadFunc, &loops);
	if (s != 0)
		errExitEN(s, "pthread_create");

	//wait for both threads to complete/terminate before continuing	
	s = pthread_join(t1, NULL);
	if (s != 0)
		errExitEN(s, "pthread_join");

	s = pthread_join(t2, NULL);
	if (s != 0)
		errExitEN(s, "pthread_join");

	//we didnt explicitly call sem_destroy(&sem) because program 
	//exits immediately, which cleans up resources automatically
	//we'd use it larger programs
	//both threads - safe to read glob now
	printf("glob = %d\n", glob);
	exit(EXIT_SUCCESS);
}


