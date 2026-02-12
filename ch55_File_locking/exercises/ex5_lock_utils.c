#include "ex5_common.h"

int lock_byte(int fd, off_t byte_pos, int cmd)
{
	struct flock fl;

	fl.l_type = F_WRLCK;
	fl.l_whence = SEEK_SET;
	fl.l_start = byte_pos;
	fl.l_len = 1;

	if (fcntl(fd, cmd, &fl) == -1)
	{
		return -1;
	}

	return 0;
}
