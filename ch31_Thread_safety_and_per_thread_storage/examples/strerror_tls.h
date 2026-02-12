#ifndef STRERROR_TLS_H
#define STRERROR_TLS_H

// Maximum error length definition (must match .c file)
#define MAX_ERROR_LEN 256  

// Function prototype for our custom thread-safe strerror()
char *strerror(int err);

#endif // STRERROR_TLS_H

