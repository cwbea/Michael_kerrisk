#include "tlpi_hdr.h"

//print error msg and exit the program
void errExit(const char *format, ...)
{
	va_list args;
	int savedErrno;

	savedErrno = errno;

	va_start(args, format);
	fprintf(stderr, "ERROR: ");
	vfprintf(stderr, format, args);
	fprintf(stderr, ": %s\n", strerror(savedErrno));
	va_end(args);

	exit(EXIT_FAILURE);
}

//print error msg but continue execution
void errMsg(const char *format, ...)
{
	va_list args;
	int savedErrno;

	savedErrno = errno;

	va_start(args, format);
	fprintf(stderr, "ERROR: ");
	vfprintf(stderr, format, args);
	fprintf(stderr, ": %s\n", strerror(savedErrno));
	va_end(args);
}

void fatal(const char *format, ...)
{
	va_list args;
	va_start(args, format);
	fprintf(stderr, "FATAL: ");
	vfprintf(stderr, format, args);
	fprintf(stderr, "\n");
	va_end(args);

	exit(EXIT_FAILURE);
}

void usageErr(const char *format, ...)
{
	va_list args;

	va_start(args, format);
	fprintf(stderr, "Usage: ");
	vfprintf(stderr, format, args);
	va_end(args);

	exit(EXIT_FAILURE);
}

//string to integer with validation
int getInt(const char *arg, int flags, const char *name)
{
	long res;
	char *endptr;

	errno = 0;
	res = strtol(arg, &endptr, 10);
	
	if (errno != 0 || *endptr != '\0' || endptr == arg)
		fatal("Invalid integer for %s: %s", name, arg);

	if (flags & GN_GT_0 && res <= 0)
		fatal("%s must be greater > 0: %ld", name, res);

	return (int) res;
}


//string to long with validation
long getLong(const char *arg, int flags, const char *name)
{
	long res;
	char *endptr;

	errno = 0;
	res = strtol(arg, &endptr, 10);

	if (errno != 0 || *endptr != '\0' || endptr == arg)
		fatal("Invalid long for %s: %s", name, arg);

	if (flags & GN_GT_0 && res <= 0)
		fatal("%s must be > 0: %ld", name, res);

	return res;
}

