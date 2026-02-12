#ifndef _TLPI_HDR_H
#define _TLPI_HDR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <mqueue.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>

#define GN_BASE_8 8
#define GN_BASE_10 10
#define GN_BASE_16 16

void usageErr(const char *format, ...);
void errExit(const char *format, ...);
int getInt(const char *str, int base, const char *name);

#endif
