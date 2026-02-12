#include "tlpi_hdr.h"


void errExit(const char *format, ...)
{
	va_list args;
	va_start(args, format);
	vfprintf(stderr, format, args);
	va_end(args);
	fprintf(stderr, "%s: %s\n", format, strerror(errno));
	exit(EXIT_FAILURE);
}

void errMsg(const char *format, ...)
{
	va_list args;
	va_start(args, format);
	vfprintf(stderr, format, args);
	va_end(args);
	fprintf(stderr, "%s: %s\n", format, strerror(errno));
}

int getInt(const char *str, int base, const char *argName)
{
	char *endptr;
	long value = strtol(str, &endptr, base);

	if (*endptr != '\0')
	{
		fprintf(stderr, "%s: invalid value for '%s'\n", str, argName);
		exit(EXIT_FAILURE);
	}

	if (value < 0 || value > INT_MAX)
	{
		fprintf(stderr, "%s: '%s' out of range\n", str, argName);
		exit(EXIT_FAILURE);
	}

	return (int)value;
}

void usageErr(const char *fmt, ...)
{
	va_list ap;
	fprintf(stderr, "Usage: ");
	va_start(ap, fmt);
	vfprintf(stderr, fmt, ap);
	va_end(ap);
	exit(EXIT_FAILURE);
}

void fatal(const char *format, ...)
{
	va_list argList;
	fflush(stdout);
	fprintf(stderr, "ERROR: ");
	va_start(argList, format);
	vfprintf(stderr, format, argList);
	va_end(argList);

	if (errno != 0)
		fprintf(stderr, " [%s]", strerror(errno));

	fprintf(stderr, "\n");
	fflush(stderr);

	exit(EXIT_FAILURE);
}


int mq_getInt(const char *str, int flags, const char *argName)
{
    char *endptr;
    long result = strtol(str, &endptr, 10);  // Convert string to long integer

    if (*endptr != '\0') {
        usageErr("%s: Invalid value for '%s'\n", argName, str);
    }

    if (flags == GN_GT_0 && result <= 0) {
        usageErr("%s: '%s' must be greater than 0\n", argName, str);
    }

    return (int) result;
}

void cmdLineErr(const char *format, ...)
{
    va_list argList;
    
    //Start processing variable arguments
    va_start(argList, format);
    
    // Print to stderr with format string and arguments 
    fprintf(stderr, "Command-line error: ");
    vfprintf(stderr, format, argList);
    
    // End variable arguments processing 
    va_end(argList);
    
    // Exit with failure status 
    exit(EXIT_FAILURE);
}
