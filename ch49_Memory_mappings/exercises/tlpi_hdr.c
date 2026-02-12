#include <stdio.h>
#include <stdlib.h>
#include "tlpi_hdr.h"

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}


