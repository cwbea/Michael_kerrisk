#include "tlpi_hdr.h"

//print error msg and exit the program
void errExit(const char *format, ...)
{
	va_list args;

	va_start(args, format);
	vfprintf(stderr, format, args);
	va_end(args);

	fprintf(stderr, ": %s\n", strerror(errno));
	exit(EXIT_FAILURE);
}

//print error msg but don't exit
void errMsg(const char *format, ...)
{
	va_list args;
	int savedErrno;

	savedErrno = errno;

	va_start(args, format);
	vfprintf(stderr, format, args);
	va_end(args);

	fprintf(stderr, ": %s\n", strerror(savedErrno));
	errno = savedErrno;
}

//print error msg and exit (without errno)
void fatal(const char *format, ...)
{
	va_list args;

	va_start(args, format);
	vfprintf(stderr, format, args);
	va_end(args);

	fprintf(stderr, "\n");
	exit(EXIT_FAILURE);
}

//print error msg to handle invalid cmd-line arg (no errno)
void usageErr(const char *format, ...)
{
	va_list argList;

	fflush(stdout);

	//print "Usage: " prefix
	fprintf(stderr, "Usage: ");

	//print the formatted error msg
	va_start(argList, format);
	vfprintf(stderr, format, argList);
	va_end(argList);

	//add newline if not already present (optional)
	fflush(stderr);

	exit(EXIT_FAILURE);
}
