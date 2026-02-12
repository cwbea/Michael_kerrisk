#ifndef TLPI_HDR_H
#define TLPI_HDR_H

#include <stdio.h>
#include <stdlib.h>

void usageErr(const char *fmt, ...);
void errExit(const char *msg);
void cmdLineErr(const char *fmt, ...);
void fatal(const char *msg);

#endif
