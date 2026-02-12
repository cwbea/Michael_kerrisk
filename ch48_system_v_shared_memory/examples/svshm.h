#ifndef SVSHM_H
#define SVSHM_H

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

void errExit(const char *msg);

void cmdLineErr(const char *msg);

long getLong(const char *str, int base, const char *name);

int getInt(const char *str, int base, const char *name);

#endif
