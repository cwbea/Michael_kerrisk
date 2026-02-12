#ifndef TLPI_HDR_H
#define TLPI_HDR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdarg.h>
#include <unistd.h>

//flags for getlong() and getInt()
#define GN_GT_0 01

//error handling functions
void errExit(const char *format, ...);
void errMsg(const char *format, ...);
void fatal(const char *format, ...);
void usageErr(const char *format, ...);

//string/integer conversion functions
long getLong(const char *arg, int flags, const char *name);
int getInt(const char *arg, int flags, const char *name);


#endif
