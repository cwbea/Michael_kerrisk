#include <sys/time.h>
#include <sys/resource.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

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
	int which;
	int prio;
	id_t who;

	if (argc != 4 || strchr("pgu", argv[1][0]) == NULL)
	{
		usageErr("%s {p|g|u} who priority\n"
			"set priority of: p=process; g=process group; "
			"u=processes for user\n", argv[0]);
	}

	which = (argv[1][0] == 'p') ? PRIO_PROCESS : (argv[1][0] == 'g') ? PRIO_PGRP :
				      					   PRIO_USER;

	who = getLong(argv[2], 0, "who");
	prio = getInt(argv[3], 0, "prio");

	if (setpriority(which, who, prio) == -1)
	{
		errExit("setpriority");
	}

	errno = 0;
	prio = getpriority(which, who);
	if (prio == -1 && errno != 0)
	{
		errExit("getpriority");
	}

	printf("Nice value = %d\n", prio);

	exit(EXIT_SUCCESS);
}


