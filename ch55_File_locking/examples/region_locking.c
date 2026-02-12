#include <fcntl.h>
#include "region_locking.h"

//private helper function
static int lockReg(int fd, int cmd, int type, int whence, int start, off_t len)
{
	struct flock fl;

	fl.l_type = type;
	fl.l_whence = whence;
	fl.l_start = start;
	fl.l_len = len;

	return fcntl(fd, cmd, &fl);
}

int lockRegion(int fd, int type, int whence, int start, int len)
{
	//calls lockReg with F_SETLK - returns immediately if lock is unavailable
	return lockReg(fd, F_SETLK, type, whence, start, len);
}

int lockRegionWait(int fd, int type, int whence, int start, int len)
{
	//calls lockReg with F_SETLKW - waits until lock becomes available
	return lockReg(fd, F_SETLKW, type, whence, start, len);
}


//public func: test if a file region is lockable
//returns: 0 if lockable, PID of process holding incompatible lock or -1 on error
pid_t regionIsLocked(int fd, int type, int whence, int start, int len)
{
	struct flock fl;

	fl.l_type = type;
	fl.l_whence = whence;
	fl.l_start = start;
	fl.l_len = len;

	//F_GETLK checks if lock is possible without actually locking 
	if (fcntl(fd, F_GETFLK, &fl) == -1)
		return -1;

	//if l_type is F_UNLCK after F_GETLK, region is available
	//otherwise, fl.l_pid contains PID of blocking process
	return (fl.l_type == F_UNLCK) ? 0 : fl.l_pid;
}

