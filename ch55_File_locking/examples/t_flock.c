#include <sys/file.h>
#include <fcntl.h>
#include "curr_time.h"
#include "tlpi_hdr.h"

int main(int argc, char *argv[])
{
	int fd, lock;
	const char *lname;

	if (argc < 3 || strcmp(argv[1], "--help") == 0 || strchr("sx", argv[2][0]) == NULL)
	{
		usageErr("%s file lock [sleep-time]\n"
			 "	'lock' is 's' (shared) or 'x' (exclusive)\n"
			 "	optionally followed by 'n' (nonblocking)\n"
			 "	'secs' specifies time to hold lock\n", argv[0]);
	}

	//det lock type from cmd line
	lock = (argv[2][0] == 's') ? LOCK_SH : LOCK_EX;

	//check if non blocking flag is specified
	if (argv[2][1] == 'n')
	{
		lock |= LOCK_NB;
	}
	
	//open the file to be locked
	fd = open(argv[1], O_RDONLY);
	if (fd == -1)
		errExit("open");

	//set human readable lock name for logging
	lname = (lock & LOCK_SH) ? "LOCK_SH" : "LOCK_EX";


	//log that we are requesting the lock
	printf("PID %ld: requesting %s at %s\n", (long) getpid(), lname, currTime("%T"));

	//attempt to acquire the lock
	if (flock(fd, lock) == -1)
	{
		//lock unavailable (only with LOCK_NB flag)
		if (errno == EWOULDBLOCK)
		{
			fatal("PID %ld: already locked - bye!", (long) getpid());
		}
		else
		{
			//some other error occurred
			errExit("flock (PID=%ld)", (long)getpid());
		}
	}

	//log successful lock acquisition
	printf("PID %ld: granted %s at %s\n", (long) getpid(), lname, currTime("%T"));

	//hold the lock for specified duration
	sleep((argc > 3) ? getInt(argv[3], GN_NONNEG, "sleep-time") : 10);	

	//log that we are releasing the lock
	printf("PID %ld: releasing %s at %s\n", (long) getpid(), lname, currTime("%T"));

	//release the lock
	if (flock(fd, LOCK_UN) == -1)
		errExit("flock");

	exit(EXIT_SUCCESS);
}
			
	





