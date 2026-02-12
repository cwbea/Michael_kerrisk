#ifndef TLPI_HDR_H
#define TLPI_HDR_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <mqueue.h>
#include <limits.h>
#include <errno.h>
#include <stdarg.h>

#define GN_BASE_8 8
#define GN_GT_0 1

void errExit(const char *format, ...);
void errMsg(const char *format, ...);
void usageErr(const char *fmt, ...);
int getInt(const char *str, int base, const char *argName);
void fatal(const char *format, ...); 
int mq_getInt(const char *str, int flags, const char *argName);
void cmdLineErr(const char *format, ...);

#endif
