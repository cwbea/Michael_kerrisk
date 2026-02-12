#ifndef STRERROR_TSD_H
#define STRERROR_TSD_H

#include <pthread.h>   
#include <stdlib.h>    
#include <stdio.h>     
#include <string.h>    

// Define max length of the error message buffer
#define MAX_ERROR_LEN 256

// Declare the thread-safe strerror replacement
char *tsd_strerror(int err);

#endif

