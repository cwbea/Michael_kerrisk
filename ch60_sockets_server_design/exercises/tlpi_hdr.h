#ifndef TLPI_HDR_H
#define TLPI_HDR_H

#define GI_GT_ZERO (1 << 0) 	//flag for getInt: value must be greater than 0

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdarg.h>

void errExit(const char *format, ...);
void fatal(const char *format, ...);
void usageErr(const char *format, ...);
int getInt(const char *str, int flags, const char *name);
void errMsg(const char *format, ...);

#endif


