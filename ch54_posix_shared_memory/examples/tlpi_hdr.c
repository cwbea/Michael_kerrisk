#include "tlpi_hdr.h"
#include <stdarg.h>

long getLong(const char *arg, int base, const char *name)
{
	char *endptr;
	long result;

	errno = 0;
	result = strtol(arg, &endptr, base);
	if (errno != 0 || *endptr != '\0')
	{
		fprintf(stderr, "Invalid %s:  '%s'\n", name, arg);
		exit(EXIT_FAILURE);
	}

	return result;
}

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void usageErr(const char *fmt, ...)
{
	va_list args;
	va_start(args, fmt);
	fprintf(stderr, "Usage: ");
	vfprintf(stderr, fmt, args);	//print formatted msg
	va_end(args);
	exit(EXIT_FAILURE);
}
