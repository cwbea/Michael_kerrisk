#include "tlpi_hdr.h"
#include <stdarg.h>

//print error msg and terminate program
void errExit(const char *format, ...)
{
	va_list args;

	va_start(args, format);
	vfprintf(stderr, format, args);
	va_end(args);

	fprintf(stderr, " [errno=%d:%s]\n", errno, strerror(errno));
	exit(EXIT_FAILURE);
}

void fatal(const char *format, ...)
{
	va_list args;

	va_start(args, format);
	vfprintf(stderr, format, args);
	va_end(args);

	fprintf(stderr, "\n");
	exit(EXIT_FAILURE);
}

//print error msg and terminate program
void usageErr(const char *format, ...)
{
	va_list args;

	fprintf(stderr, "Usage: ");
	va_start(args, format);
	vfprintf(stderr, format, args);
	va_end(args);

	exit(EXIT_FAILURE);
}

long getInt(const char *arg, int flags, const char *name)
{
	char *endptr;
	long result;

	errno = 0;
	result = strtol(arg, &endptr, 10);

	if (errno != 0 || *endptr != '\0')
	{
		fatal("Invalid integer: %s", name);
	}

	//check non-negative constaint if flag is set
	if ((flags & GN_NONNEG) && result < 0)
	{
		fatal("%s must be non-negative", name);
	}

	return result;
}

//print error msg with errno details (non-fatal)
void errMsg(const char *format, ...)
{
	va_list argList;
	int savedErrno = errno;

	va_start(argList, format);
	vfprintf(stderr, format, argList);
	va_end(argList);

	fprintf(stderr, "[errno=%d: %s]\n", savedErrno, strerror(savedErrno));
	errno = savedErrno;
}

