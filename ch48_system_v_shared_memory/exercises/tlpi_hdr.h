#ifndef TLPI_HDR_H
#define TLPI_HDR_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <limits.h>
#include <stdarg.h>

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void errMsg(const char *msg)
{
	fprintf(stderr, "%s: %s\n", msg, strerror(errno));
}


void usageErr(const char *format, ...)
{
	va_list argList;
	va_start(argList, format);
	vfprintf(stderr, format, argList);
	va_end(argList);
	exit(EXIT_FAILURE);
}


int getInt(const char *arg, int flags, const char *name)
{
	(void) flags;

	char *endptr;
	long val;

	errno = 0;
	val = strtol(arg, &endptr, 10);

	if ((errno == ERANGE && (val == LONG_MAX || val == LONG_MIN)) || 
	    (errno != 0 && val == 0))
	{
		perror("strtol");
		exit(EXIT_FAILURE);
	}

	if (endptr == arg || *endptr != '\0')
	{
		fprintf(stderr, "%s is not a valid number\n", name);
		exit(EXIT_FAILURE);
	}

	return (int) val;
}


#endif
	    

