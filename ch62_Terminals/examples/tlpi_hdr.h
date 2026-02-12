#ifndef TLPI_HDR_H
#define TLPI_HDR_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

void usageErr(const char *format, ...);
void errExit(const char *format, ...);
void errMsg(const char *format, ...);

#endif
