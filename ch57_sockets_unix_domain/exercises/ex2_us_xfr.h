#ifndef EX2_US_XFR_H
#define EX2_US_XFR_H

#include <sys/un.h>
#include <sys/socket.h>
#include "tlpi_hdr.h"

//abstract socket name (starts with null byte, no filesytem path)
#define SV_SOCK_PATH "\0us_xfr_abstract"

#define BUF_SIZE 100

#endif
