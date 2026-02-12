#ifndef TLPI_HDR_H
#define TLPI_HDR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <stdarg.h>
#include <stddef.h>

void errExit(const char *format, ...);
void errMsg(const char *format, ...);
void fatal(const char *format, ...);
void usageErr(const char *format, ...);

#endif
