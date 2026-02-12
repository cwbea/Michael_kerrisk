#include "svshm.h"
#include <errno.h>
#include <string.h>
#include <limits.h>

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void cmdLineErr(const char *msg)
{
	fprintf(stderr, "Command-line error: %s", msg);
	exit(EXIT_FAILURE);
}

long getLong(const char *str, int base, const char *name)
{
	char *endptr;
	errno = 0;
	long val = strtol(str, &endptr, base);

	if (errno != 0)
	{
		perror(name);
		exit(EXIT_FAILURE);
	}

	if (*endptr != '\0')
	{
		fprintf(stderr, "Invalid number for %s: %s\n", name, str);
		exit(EXIT_FAILURE);
	}
	return val;
}

int getInt(const char *str, int base, const char *name)
{
	long val = getLong(str, base, name); //reuse getLong for safety
	if (val < INT_MIN || val > INT_MAX)
	{
		fprintf(stderr, "Value out of range for %s: %s\n", name, str);
		exit(EXIT_FAILURE);
	}

	return (int)val;
}

