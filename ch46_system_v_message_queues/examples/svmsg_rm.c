#include <sys/types.h>
#include <sys/msg.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <stdarg.h>
#include <ctype.h>
#include <string.h>

void usageErr(const char *fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);
	fprintf(stderr, "Usage: ");
	vfprintf(stderr, fmt, ap);
	va_end(ap);
	exit(EXIT_FAILURE);
}

void errExit(const char *fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);
	vfprintf(stderr, fmt, ap);
	va_end(ap);

	if (errno != 0)
	{
		fprintf(stderr, ":%s\n", strerror(errno));
	}
	else
	{
		fprintf(stderr, "\n");
	}

	exit(EXIT_FAILURE);
}


int getInt(const char *arg, int flags, const char *name)
{
	(void) flags;

	char *endptr;
	long val;

	errno = 0;
	val = strtol(arg, &endptr, 10);

	//check if number was too big or small
	if (errno == ERANGE || val > INT_MAX || val < INT_MIN)
	{
		fprintf(stderr, "%s value out of range: %s\n", name, arg);
		exit(EXIT_FAILURE);
	}

	if (endptr == arg || *endptr != '\0')
	{
		fprintf(stderr, "Ivalid %s: %s\n", name, arg);
		exit(EXIT_FAILURE);
	}

	return (int) val;
}

int main(int argc, char *argv[])
{
	int j;

	if (argc < 1 && strcmp(argv[1], "--help") == 0)
		usageErr("%s [msqid...]\n", argv[0]);

	if (argc < 2)
		usageErr("You must supply at least one msqid on the command line\n");


	//loop through all message queues
	for (j = 1; j < argc; j++)
	{
		int msqid = getInt(argv[j], 0, "msqid");
		if (msgctl(msqid, IPC_RMID, NULL) == -1)
			errExit("msgctl %s", argv[j]);
	}

	exit(EXIT_SUCCESS);
}

	
