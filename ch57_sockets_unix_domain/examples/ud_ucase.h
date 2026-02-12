#include <sys/un.h>
#include <sys/socket.h>
#include <ctype.h>
#include "tlpi_hdr.h"

#define BUF_SIZE 10	//max size of msgs exchanged btw client and server
#define SV_SOCK_PATH "/tmp/ud_ucase"



