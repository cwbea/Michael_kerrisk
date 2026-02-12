#ifndef TLPI_HDR_H
#define TLPI_HDR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

//base constants for getLong() 
#define GN_ANY_BASE 	0
#define GN_BASE_8	8
#define GN_BASE_10	10

long getLong(const char *arg, int base, const char *name);
void errExit(const char *msg);
void usageErr(const char *fmt, ...);

#endif
