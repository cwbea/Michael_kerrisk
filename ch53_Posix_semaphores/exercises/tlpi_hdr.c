#include "tlpi_hdr.h"
#include <stdarg.h>

void errExit(const char *msg)
{
	//save errno in case fprintf changes it
	int savedErrno = errno;

	fprintf(stderr, "ERROR [%s %s] %s\n", 
		errnoName(savedErrno), 
		strerror(savedErrno),
		msg);

	exit(EXIT_FAILURE);
}

//helper function to convert errno to its name
const char *errnoName(int err)
{
	switch (err)
	{
		case EEXIST: return "EEXIST";
		case ENOENT: return "ENOENT";
		case EACCES: return "EACCES";
		case EINVAL: return "EINVAL";
		case ENOMEM: return "ENOMEM";
		case ENOSPC: return "ENOSPC";
		case EMFILE: return "EMFILE";
		case ENFILE: return "ENFILE";
		case ENAMETOOLONG: return "ENAMETOOLONG";
		case EPERM: return "EPERM";
		case EINTR: return "EINTR";
		case EAGAIN: return "EAGAIN";
		case EBUSY: return "EBUSY";
		case ETIMEDOUT: return "ETIMEDOUT";
		case EDEADLK: return "EDEADLK";
		case ESRCH: return "ESRCH";
		//Add more errno values as needed
		default: return "UNKNOWN";
	}
}

void usageErr(const char *format, ...)
{
	va_list args;
	fflush(stdout); //in case there's buffered output

	fprintf(stderr, "Usage: ");
	va_start(args, format);
	vfprintf(stderr, format, args);
	va_end(args);

	fflush(stderr);
	exit(EXIT_FAILURE);
}


int getInt(const char *str, int flags, const char *name)
{
	char *endptr;
	int base;
	long result;

	base = (flags & GN_BASE_8) ? 8 : 10;

	errno = 0;
	result = strtol(str, &endptr, base);

	if (errno != 0)
	{
		fprintf(stderr, "getInt: conversion error for '%s' (%s)\n", name, str);
		exit(EXIT_FAILURE);
	}

	if (*endptr != '\0')
	{
		fprintf(stderr, "getInt: non-numeric characters in '%s': %s\n", name, str);
		exit(EXIT_FAILURE);
	}

	if ((flags & GN_GT_0) && result <= 0)
	{
		fprintf(stderr, "getInt: '%s' must be > 0 (got %ld)\n", name, result);
		exit(EXIT_FAILURE);
	}

	return (int) result;
}

//exit with error msg using provided errno (for pthread functions)
void errExitEN(int errnum, const char *msg)
{
	fprintf(stderr, "ERROR [%s %s] %s\n",
		errnoName(errnum),
		strerror(errnum),
		msg);

	exit(EXIT_FAILURE);
}

