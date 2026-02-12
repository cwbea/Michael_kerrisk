#include <stdarg.h>
#include "tlpi_hdr.h"

//display usage error and terminate the program
void usageErr(const char *format, ...)
{
	va_list argList;
	fflush(stdout);
	fprintf(stderr, "Usage: ");
	va_start(argList, format);
	vfprintf(stderr, format, argList);
	va_end(argList);
	exit(EXIT_FAILURE);
}


//display system error and terminate the program
void errExit(const char *format, ...)
{
	va_list argList;
	int savedErrno = errno;
	fflush(stdout);
	va_start(argList, format);
	vfprintf(stderr, format, argList);
	va_end(argList);
	fprintf(stderr, ": %s\n", strerror(savedErrno));
	fflush(stderr);
	exit(EXIT_FAILURE);
}

void errMsg(const char *format, ...)
{
	va_list argList;
	fflush(stdout);
	va_start(argList, format);
	vfprintf(stderr, format, argList);
	va_end(argList);
	exit(EXIT_FAILURE);
}
