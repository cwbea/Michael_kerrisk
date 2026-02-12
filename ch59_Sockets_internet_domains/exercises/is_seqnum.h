#ifndef IS_SEQNUM_H
#define IS_SEQNUM_H

#include <netinet/in.h>
#include <sys/socket.h>
#include <stdint.h>
#include <signal.h>
#include <stddef.h>
#include "tlpi_hdr.h"
#include "ex1_read_line.h"


//port number as string for getaddrinfo()
#define PORT_NUM "50000"

//maximum length for integer string representation
//enough for 32-bit int plus sign, newline and null-terminator
#define INT_LEN 30

#endif
