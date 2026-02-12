#include <sys/socket.h>
#include <sys/un.h>
#include <fcntl.h>
#include <stdbool.h>
#include <unistd.h>
#include "unix_sockets.h"
#include "tlpi_hdr.h"

//filesystem path for the unix domain socket
//both sender and receiver will use this same 
//path to communicate
#define SOCK_PATH "scm_rights"
