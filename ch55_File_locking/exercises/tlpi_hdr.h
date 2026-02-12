#ifndef TLPI_HDR_H
#define TLPI_HDR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

//flags for getInt()
#define GN_NONNEG 01	//value must be >= 0

void errExit(const char *format, ...);
void fatal(const char *format, ...);
void usageErr(const char *format, ...);
long getInt(const char *arg, int flags, const char *name);
void errMsg(const char *format, ...);

#endif


