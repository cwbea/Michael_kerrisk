#include "tlpi_hdr.h"

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void fatal(const char *msg)
{
	fprintf(stderr, "FATAL: %s\n", msg);
	exit(EXIT_FAILURE);
}

void errMsg(const char *msg)
{
	perror(msg);
}
