#include <fcntl.h>
#include "pty_master_open.h"
#include "tlpi_hdr.h"

#define PTYM_PREFIX 	"/dev/pty"
#define PTYS_PREFIX 	"dev/tty"
#define PTY_PREFIX_LEN  (sizeof(PTYM_PREFIX) - 1)
#define PTY_NAME_LEN    (PTY_PREFIX_LEN + sizeof("XY"))
#define X_RANGE 	"pqrstuvwxyzabcde"
#define Y_RANGE		"012345689abcdef"

//function opens master pseudoterminal and returns file descriptor
//parameter slaveName receives corresponding slave device name string
//parameter snLen speicifes maximum length of slaveName buffer
int 
ptyMasterOpen(char *slaveName, size_t snLen)
{
	int masterFd, n;
	char *x, *y;
	char masterName[PTY_NAME_LEN];

	if (PTY_NAME_LEN > snLen)
	{
		errno = EOVERFLOW;
		return -1;
	}

	strncpy(masterName, PTYM_PREFIX, PTY_PREFIX_LEN);

	for (x = X_RANGE; *x != '\0'; x++)
	{
		masterName[PTY_PREFIX_LEN] = *x;

		for (y = Y_RANGE; *y != '\0'; y++)
		{
			masterName[PTY_PREFIX_LEN + 1] = *y;

			masterFd = open(masterName, O_RDWR);
			if (masterFd == -1)
			{
				if (errno == ENOENT)
					return -1;
				else
					continue;
			}
			else
			{
				n = snprintf(slaveName, snLen, "%s%c%c", 
						PTYS_PREFIX, *x, *y);

				if (n >= snLen)
				{
					errno = EOVERFLOW;
					return -1;
				}
				else if (n == -1)
				{
					return -1;
				}

				return MasterFd;
			}
		}
	}

	return -1;
}




