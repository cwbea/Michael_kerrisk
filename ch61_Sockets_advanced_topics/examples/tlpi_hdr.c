#include "tlpi_hdr.h"

//system call errors and exit
void errExit(const char *format, ...)
{
	va_list argList;
	va_start(argList, format);
	fprintf(stderr, "ERROR [");
	vfprintf(stderr, format, argList);
	fprintf(stderr, "]: %s\n", strerror(errno));
	va_end(argList);
	exit(EXIT_FAILURE);
}

//logic/non-system call errors and exit
void fatal(const char *format, ...)
{
	va_list argList;
	va_start(argList, format);
	fprintf(stderr, "FATAL: ");
	vfprintf(stderr, format, argList);
	fprintf(stderr, "\n");
	va_end(argList);
	exit(EXIT_FAILURE);
}

//usage instructions and exits
void usageErr(const char *format, ...)
{
	va_list args;
	va_start(args, format);
	fprintf(stderr, "Usage: ");
	vfprintf(stderr, format, args);
	va_end(args);
	exit(EXIT_FAILURE);
}

//error msg with errno details, no exit
void errMsg(const char *format, ...)
{
	va_list argList;
	int savedErrno = errno;

	va_start(argList, format);
	fprintf(stderr, "ERROR [");
	vfprintf(stderr, format, argList);
	fprintf(stderr, "]: %s\n", strerror(savedErrno));
	va_end(argList);

	errno = savedErrno;
}

//converts string to integer with basic validation, returns int result
int getInt(const char *str, int flags, const char *name)
{
	char *endptr;
	long result;

	errno = 0;

	result = strtol(str, &endptr, 10);

	if (errno != 0 || *endptr != '\0')
		usageErr("Invalid integer: %s\n", name);

	if ((flags & GI_GT_ZERO) && result <= 0)
		usageErr("%s must be > 0\n", name);

	return (int) result;
}

