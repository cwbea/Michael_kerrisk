#ifndef EX5_COMMON_H
#define EX5_COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>

#define NUM_LOCKS 40001
#define MAX_BYTE 80000
#define TEST_FILE "lockfile.dat"
#define NUM_ATTEMPTS 10000

#endif
