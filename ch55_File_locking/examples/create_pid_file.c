#include <sys/stat.h>
#include <fcntl.h>
#include "region_locking.h"
#include "create_pid_file.h"
#include "tlpi_hdr.h"

#define BUF_SIZE 100

int createPidFile(const char *progName, const char *pidFile, int flags)
{
	//create the file
	int fd;
	
	fd = open(pidFile, O_RDWR | O_CREAT, S_IRUSR | S_IWUSR);
	if (fd == -1)
	{
		errExit("Could not open PID file %s", pidFile);
	}

	//lock the file
	//0,0 means lock entire file
	if (lockRegion(fd, F_WRLCK, SEEK_SET, 0, 0) == -1)
	{
		//if lock fails because someone else holds it:
		if (errno == EACCES || errno == EAGAIN)
		{
			fatal("PID file '%s' is locked; probably '%s' is already running",
			       pidFile, progName);
		}
		else
		{
			//some other error occurred
			errExit("Unable to lock PID file '%s'", pidFile);
		}
	}

	//write our pid into the file
	
	//clear old content in the file
	if (ftruncate(fd, 0) == -1)
		errExit("Could not truncate PID file '%s'", pidFile);

	//get our process ID and format it as a string in buf
	snprintf(buf, BUF_SIZE, "%ld\n", (long) getpid());

	//write the PID string from buf into the file
	if (write(fd, buf, strlen(buf)) != strlen(buf))
		fatal("Writing to PID file '%s'", pidFile);

	//success! The pidfile now contains our PID and is locked
	return fd;
}
					

