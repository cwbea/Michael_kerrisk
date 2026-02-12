#ifndef TLPI_HDR_H
#define TLPI_HDR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define GN_BASE_8 0x01   //use base 8 (octal)
#define GN_GT_0  0x02    //value must be greater than 0

void errExit(const char *msg);
const char *errnoName(int err);
void usageErr(const char *format, ...);
int getInt(const char *str, int flags, const char *name);
void errExitEN(int errnum, const char *msg);

#endif

