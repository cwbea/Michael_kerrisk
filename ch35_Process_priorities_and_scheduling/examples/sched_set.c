#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>

static void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

static void usageErr(const char *msg, const char *progName)
{
	fprintf(stderr, msg, progName);
	exit(EXIT_FAILURE);
}

static long getLong(const char *arg, int flags, const char *name)
{
	char *endptr;
	long val;

	val = strtol(arg, &endptr, 10);

	if (*endptr != '\0')
	{
		fprintf(stderr, "%s: not a valid number\n", name);
		exit(EXIT_FAILURE);
	}

	return val;
}

static int getInt(const char *arg, int flags, const char *name)
{
	long val = getLong(arg, flags, name);
	return (int) val;
}


int main(int argc, char *argv[])
{
	int j;
	int pol;
	struct sched_param sp;

	if (argc < 3 || strchr("rfo"
#ifdef SCHED_BATCH
				"b"
#endif
#ifdef SCHED_IDLE
				"i"
#endif
				, argv[1][0]) == NULL)
	{
		usageErr("%s policy priority [pid...]\n"
			"policy is 'r' (RR), 'f' (FIFO), "
#ifdef SCHED_BATCH
			"'b' (BATCH), "
#endif
#ifdef SCHED_IDLE
			"'i' (IDLE), "
#endif
			"or 'o' (OTHER)\n", argv[0]);
	}
	

	//Determine scheduling policy
	
	pol = (argv[1][0] == 'r') ? SCHED_RR : (argv[1][0] == 'f') ? SCHED_FIFO :
#ifdef SCHED_BATCH
	       (argv[1][0] == 'b') ? SCHED_BATCH :
#endif
#ifdef SCHED_IDLE
	       (argv[1][0] == 'i') ? SCHED_IDLE :
#endif
	       SCHED_OTHER;


	//Set scheduling priority
	sp.sched_priority = getInt(argv[2], 0, "priority");

	for (j = 3; j < argc; j++)
	{
		pid_t pid = (pid_t) getLong(argv[j], 0, "pid");

		if (sched_setscheduler(pid, pol, &sp) == -1)
		{
			errExit("sched_setscheduler");
		}
	}

	exit(EXIT_SUCCESS);
}
	

	





	

