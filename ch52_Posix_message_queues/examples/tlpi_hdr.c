#include "tlpi_hdr.h"
#include <stdarg.h>

void usageErr(const char *format, ...)
{
	va_list args;
	fprintf(stderr, "Usage: ");
	va_start(args, format);
	vfprintf(stderr, format, args);
	va_end(args);
	exit(EXIT_FAILURE);
}

void errExit(const char *format, ...)
{
	va_list args;
	va_start(args, format);
	fprintf(stderr, "Error: ");
	vfprintf(stderr, format, args);
	va_end(args);
	fprintf(stderr, ": %s\n", strerror(errno));
	exit(EXIT_FAILURE);
}

int getInt(const char *str, int base, const char *name)
{
	char *endptr;
	long int value = strtol(str, &endptr, base);

	if (*endptr != '\0')
	{
		fprintf(stderr, "%s: Invalid number '%s'\n", name, str);
		exit(EXIT_FAILURE);
	}

	//check if the value is a valid octal number
	if (value < 0 || value > 0777)
	{
		fprintf(stderr, "%s: Invalid value '%s' (must be between 0 and 0777)\n",
				name, str);
		
		exit(EXIT_FAILURE);
	}

	return (int) value;
}

