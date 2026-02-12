#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/sem.h>
#include <ctype.h>
#include <time.h>
#include <errno.h>
#include <unistd.h>
#include <stdarg.h>

#define MAX_SEMOPS 1000

static void usageError(const char *progName)
{
	fprintf(stderr, "Usage: %s semid op[,op...] ...\n\n", progName);
	fprintf(stderr, " 'op' is either: <sem#>{+|-}<value>[n][u]\n");
	fprintf(stderr, "or: <sem#>=0[n]\n");
	fprintf(stderr, "\"n\" means include IPC_NOWAIT in 'op'\n");
	fprintf(stderr, "\"u\" means include SEM_UNDO in 'op'\n\n");
	exit(EXIT_FAILURE);
}

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void fatal(const char *msg)
{
	fprintf(stderr, "Fatal error: %s\n", msg);
	exit(EXIT_FAILURE);
}

void cmdLineErr(const char *format, ...)
{
	va_list args;
	va_start(args, format);
	vfprintf(stderr, format, args);
	fprintf(stderr, "\n");
	va_end(args);
	exit(EXIT_FAILURE);
}

int getInt(const char *str, int flags, const char *varName)
{
	(void) flags;

	char *endptr;
	long val = strtol(str, &endptr, 0);
	if (*endptr != '\0')
	{
		fprintf(stderr, "Invalid integer for %s: %s\n", varName, str);
		exit(EXIT_FAILURE);
	}

	return (int)val;
}


static int parseOps(char *arg, struct sembuf sops[])
{
	char *sign, *flags;
	int numOps = 0;
	char *remaining = arg;

	while (*remaining != '\0')
	{
		if (numOps >= MAX_SEMOPS)
			cmdLineErr("Too many operations (maximum=%d)", MAX_SEMOPS);

		if (!isdigit((unsigned char)*remaining))
			cmdLineErr("Expected a digit at start: %s", arg);
		
		//read semaphore number
		sops[numOps].sem_num = strtol(remaining, &sign, 10);

		//expect +, -, or =
		if (*sign == '\0' || strchr("+-=", *sign) == NULL)
			cmdLineErr("Expected '+', '-', or '=' in %s", arg);

		//next must be a digit (the value)
		if (!isdigit((unsigned char)*(sign + 1)))
			cmdLineErr("Expected digit after '%c' in %s", *sign, arg);

		//read the value (e.g., +1 or -2
		sops[numOps].sem_op = strtol(sign + 1, &flags, 10);

		//adjust sign manually if '-' was used
		if (*sign == '-')
			sops[numOps].sem_op = -sops[numOps].sem_op;

		//if '=' was used, operation should be '=0'
		else if (*sign == '=' && sops[numOps].sem_op != 0)
			cmdLineErr("Expected '=0' in %s", arg);

		//initialize flags
		sops[numOps].sem_flg = 0;

		//handle optional flags: 'n' (no wait) or 'u' (undo)
		for (; *flags == 'n' || *flags == 'u'; flags++)
		{
			if (*flags == 'n')
				sops[numOps].sem_flg |= IPC_NOWAIT;

			else if (*flags == 'u')
				sops[numOps].sem_flg |= SEM_UNDO;
		}

		//if there's a comma, skip it and continue
		if (*flags == ',')
		{
			remaining = flags + 1;
		}
		
		else if (*flags == '\0')
		{

			break; //done
		}

		else
		{
			cmdLineErr("Bad trailing character (%c) in %s", *flags, arg);
		}

		numOps++;
	}

	return numOps + 1;
}
	

const char *currTime(const char *format)
{
	static char buffer[100]; //static, so it remains valid after function ends
	time_t t = time(NULL);  //get current time in secs since the epoch
	struct tm *tm_info = localtime(&t); //convert to local time
	strftime(buffer, sizeof(buffer), format, tm_info); //fmt time
	return buffer;
}

	

int main(int argc, char *argv[])
{
	struct sembuf sops[MAX_SEMOPS];
	int ind, nsops;

	if (argc < 3 || strcmp(argv[1], "--help") == 0)
		usageError(argv[0]);

	for (ind = 2; argv[ind] != NULL; ind++)
	{
		nsops = parseOps(argv[ind], sops);

		printf("%5ld, %s: about to semop() [%s]\n",
			(long)getpid(), currTime("%T"), argv[ind]);

		if (semop(getInt(argv[1], 0, "semid"), sops, nsops) == -1)
			errExit("semop");

		printf("%5ld, %s: semop() completed [%s]\n",
			(long)getpid(), currTime("%T"), argv[ind]);
	}

	exit(EXIT_SUCCESS);
}

