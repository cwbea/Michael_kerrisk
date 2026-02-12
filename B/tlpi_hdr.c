#include <stdarg.h>
#include <errno.h>
#include <limits.h>
#include "tlpi_hdr.h"

#define MAX_ENAME 133

//internal helper for all error functions
static void outputError(int useErr, int err, int flushStdout, 
		const char *format, va_list ap)
{
	char buf[500];
	char userMsg[400];
	char errText[100];

	vsnprintf(userMsg, sizeof(userMsg), format, ap);

	if (useErr)
	{
		snprintf(errText, sizeof(errText), "[%s]", strerror(err));
	}
	else
	{
		errText[0] = '\0';
	}

	int len = snprintf(buf, sizeof(buf), "ERROR%s %s\n", errText, userMsg);
	if (len < 0 || (size_t)len >= sizeof(buf))
	{
		buf[sizeof(buf) - 1] = '\0';
	}

	if (flushStdout)
		fflush(stdout);

	fputs(buf, stderr);
	fflush(stderr);
}

//print an error msg but do not exit
void errMsg(const char *format, ...)
{
	va_list argList;
	int savedErrno;

	savedErrno = errno;

	va_start(argList, format);
	outputError(TRUE, errno, TRUE, format, argList);
	va_end(argList);

	errno = savedErrno;
}

//print an error msg and terminate the program
void errExit(const char *format, ...)
{
	va_list argList;
	va_start(argList, format);
	outputError(TRUE, errno, TRUE, format, argList);
	va_end(argList);
	exit(EXIT_FAILURE);
}

//print an error msg and terminate the program immediately
//uses _exit() so stdio buffers aren't flushed in child processes
void err_exit(const char *format, ...)
{
	va_list argList;
	va_start(argList, format);
	outputError(TRUE, errno, FALSE, format, argList);
	va_end(argList);
	_exit(EXIT_FAILURE);
}

//print an error msg for a specific errno value
void errExitEN(int errnum, const char *format, ...)
{
	va_list argList;
	va_start(argList, format);
	outputError(TRUE, errnum, TRUE, format, argList);
	va_end(argList);
	exit(EXIT_FAILURE);
}

//print an error mesg withot errno and exit
void fatal(const char *format, ...)
{
	va_list argList;
	va_start(argList, format);
	outputError(FALSE, 0, TRUE, format, argList);
	va_end(argList);
	exit(EXIT_FAILURE);
}

//print usage info and exit
void usageErr(const char *format, ...)
{
	va_list argList;
	fflush(stdout);
	fprintf(stderr, "Usage: ");
	va_start(argList, format);
	vfprintf(stderr, format, argList);
	va_end(argList);
	fflush(stderr);
	exit(EXIT_FAILURE);
}

//print cmd-line argument error and exit
void cmdLineErr(const char *format, ...)
{
	va_list argList;
	fflush(stdout);
	fprintf(stderr, "Command-line usage error: ");
	va_start(argList, format);
	vfprintf(stderr, format, argList);
	va_end(argList);
	fflush(stderr);
	exit(EXIT_FAILURE);
}

//common failure handler for getInt/getLong
static void gnFail(const char *fname, const char *msg, const char *arg, const char *name)
{
	fprintf(stderr, "%s error", fname);

	if (name != NULL)
		fprintf(stderr, " (in %s)", name);

	fprintf(stderr, ": %s\n", msg);

	if (arg != NULL && *arg != '\0')
		fprintf(stderr, "	offending text: %s\n", arg);

	exit(EXIT_FAILURE);
}

//core numeric parsing routine for getInt() and getLong()
static long getNum(const char *fname, const char *arg, int flags, const char *name)
{
	long res;
	char *endptr;
	int base;

	if (arg == NULL || *arg == '\0')
		gnFail(fname, "null or empty string", arg, name);

	base = (flags & GN_ANY_BASE) ? 0 : (flags & GN_BASE_10) ? 10 : 0;

	errno = 0;

	res = strtol(arg, &endptr, base);

	if (errno != 0)
		gnFail(fname, "strtol() failed", arg, name);

	if (*endptr != '\0')
		gnFail(fname, "nonnumeric characters", arg, name);

	if ((flags & GN_NONNEG) && res < 0)
		gnFail(fname, "negative values are not allowed", arg, name);

	if ((flags & GN_GT_0) && res <= 0)
		gnFail(fname, "value must be > 0", arg, name);

	return res;
}

//parse string into a long
long getLong(const char *arg, int flags, const char *name)
{
	return getNum("getLong", arg, flags, name);
}


//parse string into an int
int getInt(const char *arg, int flags, const char *name)
{
	long res;
	res = getNum("getInt", arg, flags, name);

	if (res > INT_MAX || res < INT_MIN)
		gnFail("getInt", "integer out of range", arg, name);

	return (int) res;
}





