#include <stdio.h>
#include <stdlib.h>
#include <sched.h>
#include <errno.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	int j;
	int pol;
	struct sched_param sp;

	for (j = 1; j < argc; j++)
	{
		errno = 0;
		long pid = strtol(argv[j], NULL, 10);

		if (errno != 0 || pid <= 0)
		{
			fprintf(stderr, "invalid PID: %s\n", argv[j]);
			exit(EXIT_FAILURE);
		}

		pol = sched_getscheduler((pid_t) pid);
		if (pol == -1)
		{
			perror("sched_getscheduler");
			exit(EXIT_FAILURE);
		}

		if (sched_getparam((pid_t) pid, &sp) == -1)
		{
			perror("sched_getparam");
			exit(EXIT_FAILURE);
		}

		printf("%s: %-5s, %2d\n", argv[j],
			       	(pol == SCHED_OTHER) ? "OTHER" : 
				(pol == SCHED_RR) ? "RR" :
				(pol == SCHED_FIFO) ? "FIFO" :
#ifdef SCHED_BATCH
				(pol == SCHED_BATCH) ? "BATCH" :
#endif
#ifdef SCHED_IDLE
				(pol == SCHED_DEADLINE) ? "DEADLINE" :
#endif
				"???",
				sp.sched_priority);
	}

	exit(EXIT_SUCCESS);
}

