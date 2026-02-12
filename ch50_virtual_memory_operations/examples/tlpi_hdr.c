#include "tlpi_hdr.h"
#include <stdarg.h>

void errExit(const char *msg)
{
	fprintf(stderr, "%s: %s\n", msg, strerror(errno));
	exit(EXIT_FAILURE);
}

void usageErr(const char *format, ...)
{
	va_list argList;
	
	fprintf(stderr, "Usage: ");
	va_start(argList, format);
	vfprintf(stderr, format, argList);
	va_end(argList);

	exit(EXIT_FAILURE);
}

long getInt(const char *arg, int flags, const char *name)
{
	char *endptr;
	long val;

	val = strtol(arg, &endptr, 10);
	if (*endptr != '\0')
		usageErr("Invalid integer for %s\n", name);

	if ((flags & GN_GT_0) && val <= 0)
		usageErr("%s must be > 0\n", name);

	return val;
}
