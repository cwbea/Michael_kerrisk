#define _GNU_SOURCE

#include <sys/socket.h>
#include <sys/un.h>
#include <stdbool.h>
#include "unix_sockets.h"
#include "tlpi_hdr.h"

#define SOCK_PATH "scm_cred"
