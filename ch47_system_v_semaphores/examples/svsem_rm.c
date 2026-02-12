#include <stdio.h>
#include <sys/types.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdarg.h>
#include <sys/sem.h>
#include "semun.h"

void usageErr(const char *format, ...)
{
	va_list ap;
	va_start(ap, format);
	vfprintf(stderr, format, ap);
	va_end(ap);
	exit(EXIT_FAILURE);
}

void errExit(const char *format, ...)
{
	char buf[512];
	va_list ap;
	va_start(ap, format);
	vsnprintf(buf, sizeof(buf), format, ap);
	va_end(ap);
	perror(buf);
	exit(EXIT_FAILURE);
}

int getInt(const char *s, int flags, const char *name)
{
	(void)flags;
	char *endptr;
	long val = strtol(s, &endptr, 0);
	if (*endptr != '\0')
	{
		fprintf(stderr, "Invalid integer for %s: %s\n", name, s);
		exit(EXIT_FAILURE);
	}

	return (int)val;
}


int main(int argc, char *argv[])
{
	union semun dummy;

	if (argc > 1 && strcmp(argv[1], "--help") == 0)
		usageErr("Usage: %s [semid...]\n", argv[0]);

	if (argc < 2)
	{
		usageErr("Usage: %s semid [semid...]\n", argv[0]);
	}

	for (int j = 1; j < argc; j++)
	{
		int semid = getInt(argv[j], 0, "semid");
		if (semctl(semid, 0, IPC_RMID, dummy) == -1)
			errExit("semctl %s", argv[j]);
		else
			printf("Removed semaphore set %d\n", semid);
	}

	exit(EXIT_SUCCESS);
}
