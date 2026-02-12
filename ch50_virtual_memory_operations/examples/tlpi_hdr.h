#ifndef TLPI_HDR_H
#define TLPI_HDR_H

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <limits.h>

void errExit(const char *msg);
void usageErr(const char *fmt, ...);
long getInt(const char *arg, int flags, const char *name);

//flag for getInt
#define GN_GT_0 1

#endif

