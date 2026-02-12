#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdarg.h>


void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void fatal(const char *msg)
{
	fprintf(stderr, "%s\n", msg);
	exit(EXIT_FAILURE);
}

void usageErr(const char *msg, ...)
{
	va_list ap;
	va_start(ap, msg);
	vfprintf(stderr, msg, ap);
	va_end(ap);
	exit(EXIT_FAILURE);
}

void cmdLineErr(const char *fmt, ...)
{
	va_list argList;
	va_start(argList, fmt);
	fprintf(stderr, "Command-line error: ");
	vfprintf(stderr, fmt, argList);
	va_end(argList);
	exit(EXIT_FAILURE);
}
	


