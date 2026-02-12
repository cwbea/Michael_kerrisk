#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>
#include <limits.h>
#include <sys/types.h>
#include <sys/sem.h>
#include <stdarg.h>

#define MAX_SEMOPS 1000

static void usageError(const char *progName)
{
	fprintf(stderr, "Usage: %s semid op[,op...] ...\n\n", progName);
	fprintf(stderr, "'op' is either: <sem#>{+|-}<value>[n][u]\n");
	fprintf(stderr, "or: <sem#>=0[n]\n");
	fprintf(stderr, "\"n\" means include IPC_NOWAIT in 'op'\n");
	fprintf(stderr, "The operations in each argument are "
		        "performed in a single semop() call\n\n");
	fprintf(stderr, "e.g.: %s 12345 0+1,1-2un\n", progName);
	exit(EXIT_FAILURE);
}

char *currTime(const char *fmt)
{
	static char buf[100];
	time_t t;
	struct tm *tm_info;
	size_t s;

	t = time(NULL);
	tm_info = localtime(&t);

	if (fmt == NULL)
		fmt = "%c";

	s = strftime(buf, sizeof(buf), fmt, tm_info);
	if (s == 0)
		snprintf(buf, sizeof(buf), "???time error???");

	return buf;
}

void errExit(const char *fmt, ...)
{
	va_list argList;
	fflush(stdout);
	fprintf(stderr, "ERROR: ");
	va_start(argList, fmt);
	vfprintf(stderr, fmt, argList);
	va_end(argList);
	fprintf(stderr, " (%s)\n", strerror(errno));
	exit(EXIT_FAILURE);
}

void fatal(const char *fmt, ...)
{
	va_list argList;
	fflush(stdout);
	fprintf(stderr, "FATAL: ");
	va_start(argList, fmt);
	vfprintf(stderr, fmt, argList);
	va_end(argList);
	fputc('\n', stderr);
	exit(EXIT_FAILURE);
}


void cmdLineErr(const char *fmt, ...)
{
	va_list argList;
	fflush(stdout);
	fprintf(stderr, "COMMAND LINE ERROR: ");
	va_start(argList, fmt);
	vfprintf(stderr, fmt, argList);
	va_end(argList);
	fputc('\n', stderr);
	exit(EXIT_FAILURE);
}

int getInt(const char *arg, int flags, const char *name)
{
	(void) flags;

	char *endptr;
	long val;

	errno = 0;
	val = strtol(arg, &endptr, 0);

	if (errno != 0)
		errExit("strtol() failed for %s", name);

	if (*endptr != '\0')
		cmdLineErr("Non-numeric characters in %s: \"%s\"", name, arg);

	if (val > INT_MAX || val < INT_MIN)
		cmdLineErr("Integer out of range for %s", name);

	return (int) val;
	
}


int parseOps(char *arg, struct sembuf sops[])
{
	char *comma, *sign, *remaining, *flags;
	int numOps;

	for (numOps = 0, remaining = arg; ;numOps++)
	{
		if (numOps >= MAX_SEMOPS)
			cmdLineErr("Too many operations (maximum=%d): \"%s\"", 
					                        MAX_SEMOPS, arg);

		if (*remaining == '\0')
			fatal("Trailing comma or empty argument: \"%s\"", arg);

		if (!isdigit((unsigned char)*remaining))
			cmdLineErr("Expected initial digit: \"%s\"", arg);

		//parse semaphore number
		sops[numOps].sem_num = strtol(remaining, &sign, 10);

		//check valid operator
		if (*sign == '\0' || strchr("+-=", *sign) == NULL)
			cmdLineErr("Expected digit after '+', '-', or '=' in \"%s\"", 
					  arg);

		//parse operation value
		sops[numOps].sem_op = strtol(sign + 1, &flags, 10);

		//if it's a minus operation, invert the value
		if (*sign == '-')
			sops[numOps].sem_op = -sops[numOps].sem_op;
		
		else if (*sign == '=' && sops[numOps].sem_op != 0)
			cmdLineErr("Expected '=0' in \"%s\"", arg);

		//set flags like IPC_NOWAIT or SEM_UNDO
		sops[numOps].sem_flg = 0;
		for (; *flags == 'n' || *flags == 'u'; flags++)
		{
			if (*flags == 'n')
				sops[numOps].sem_flg |= IPC_NOWAIT;

			else if (*flags == 'u')
				sops[numOps].sem_flg |= SEM_UNDO;
		}

		//validate trailing characters
		if (*flags != ',' && *flags != '\0')
			cmdLineErr("Bad trailing character (%c) in \"%s\"", *flags, arg);

		//find next comma
		comma = strchr(remaining, ',');
		if (comma == NULL)
			break;
		else
			remaining = comma + 1;
	}

	return numOps;
}


int main(int argc, char *argv[])
{
	struct sembuf sops[MAX_SEMOPS];
	int ind, nsops;

	if (argc < 2 || strcmp(argv[1], "--help") == 0)
		usageError(argv[0]);

	for (ind = 2; ind < argc; ind++)
	{
		nsops = parseOps(argv[ind], sops);

		printf("%5ld, %s: about to semop() [%s]\n",
			(long) getpid(), currTime("%T"), argv[ind]);

		if (semop(getInt(argv[1], 0, "semid"), sops, nsops) == -1)
			errExit("semop (PID=%ld)", (long) getpid());

		printf("%5ld, %s: semop() completed [%s]\n",
			(long) getpid(), currTime("%T"), argv[ind]);
	}

	exit(EXIT_SUCCESS);
}






	

