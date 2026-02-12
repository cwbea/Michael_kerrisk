#include <sys/stat.h>    
#include <fcntl.h>       
#include <unistd.h>      
#include <stdio.h>       
#include <stdlib.h>      
#include <errno.h>       
#include <string.h>      
#include <time.h>        

#define DEFAULT_SLEEPTIME 8   // Sleep 8 seconds between retries (man page default)
#define DEFAULT_RETRIES -1    // Retry forever by default (man page default)

// global settings that can change as we process arguments left-to-right 
static int g_retries = DEFAULT_RETRIES;      // How many times to retry
static int g_sleeptime = DEFAULT_SLEEPTIME;  // Seconds between retries
static int g_locktimeout = 0;                // Remove stale locks after N seconds
static int g_invert = 0;                     // -!  flag:  invert exit status
static int g_suspend = 0;                    // -ml flag: use pause() instead of sleep()

static void usage(const char *progname)
{
    fprintf(stderr, "Usage:  %s [options] file.. .\n", progname);
    fprintf(stderr, "Options:\n");
    fprintf(stderr, "  -sleeptime | -s  Seconds to sleep between retries (default: 8)\n");
    fprintf(stderr, "  -retries | -r    Number of retries (default: -1 = forever)\n");
    fprintf(stderr, "  -locktimeout | -l  Lock timeout in seconds\n");
    fprintf(stderr, "  -!               Invert exit status\n");
    fprintf(stderr, "  -ml              Suspend while waiting\n");
    exit(EXIT_FAILURE);
}

//try to create lock file atomically
static int try_create_lock(const char *lockfile)
{
	int fd;
	char pidbuf[32];

	//0444 = read-only as per man page requirement
	fd = open(lockfile, O_WRONLY | O_CREAT | O_EXCL, 0444);
	if (fd == -1)
	{
		if (errno == EEXIST)
		{
			return 0; //lock already exists (someone has it)
		}

		//real error (permission denied, disk full, etc.)
		perror(lockfile);
		return -1;
	}

	//write pid to lock file
	snprintf(pidbuf, sizeof(pidbuf), "%10ld\n", (long)getpid());
	if (write(fd, pidbuf, strlen(pidbuf)) == -1)
	{
		perror("write");
	}

	close(fd);

	return 1; //success! we got the lock
}

//check if lock file is stale based on timout
static int is_stale_lock(const char *lockfile, int timeout)
{
	struct stat sb; //file status buffer
	time_t now;

	//if user don't specify -l timeout, 
	//we never consider locks stale
	if (timeout <= 0)
	{
		return 0; //no timeout configured; can't be stale
	}

	//get file metadata (modification time, etc.)
	if (stat(lockfile, &sb) == -1)
	{
		return 0;  //can't stat file - assume not stale (safe default)
	}

	now = time(NULL);

	//check if lock is older than timeout
	if ((now - sb.st_mtime) > timeout)
	{
		return 1; //lock is stale - too old
	}

	return 0;   //lock is fresh
}

//acquire a single lock file with retry logic
static int acquire_lock(const char *lockfile)
{
	int attempt = 0;
	int result;  //return value from try_create_lock()

	while (1)
	{
		//try to create the lock atomically
		result = try_create_lock(lockfile);

		if (result == 1)
		{
			return 0; //success! lock acquired 
		}

		if (result == -1)
		{
			return -1; //real error (not EEXIST), don't retry
		}

		//lock exists (result == 0) - need to retry

		//check if lock is stale and remove it
		if (g_locktimeout > 0 && is_stale_lock(lockfile, g_locktimeout))
		{
			fprintf(stderr, "Removing stale lockfile %s\n", lockfile);
			if (unlink(lockfile) == 0)
			{
				continue; //successfully removed - try again immediately
			}
		}

		//check if we've exhausted our retries
		//if g_retries == -1: retry forever
		if (g_retries != -1 && attempt >= g_retries)
		{
			return -1; //give up - retries exhausted
		}

		attempt++;

		//wait before next retry
		if (g_suspend)
		{
			pause(); //suspend until signal (SIGCONT)
		}
		else
		{
			sleep(g_sleeptime); //sleep N seconds
		}
	}
}
			
//remove all lock files in the list
static void remove_locks(char **lockfiles, int count)
{
	int i;

	for (i = 0; i < count; i++)
	{
		if (lockfiles[i] != NULL)
		{
			unlink(lockfiles[i]);
		}
	}
}

int main(int argc, char *argv[])
{
	char **lockfiles;	   //array to store lockfile path
	int lockfiles_count = 0;  //how many lockfiles we've found
	int max_lockfiles;	  //max possible lockfiles
	int i;

	if (argc < 2)
	{
		usage(argv[0]);
	}

	//allocate space for lockfile names (worst case: all args are lockfiles)
	max_lockfiles = argc;
	lockfiles = calloc(max_lockfiles, sizeof(char *));
	if (lockfiles == NULL)
	{
		perror("calloc");
		exit(EXIT_FAILURE);
	}
	
	//process args left to right (man page requirement)
	for (i = 1; i < argc; i++)
	{
		char *arg = argv[i];

		//check for -r or -retries flag
		if (strcmp(arg, "-r") == 0 || strcmp(arg, "-retries") == 0)
		{
			if (i + 1 >= argc)
			{
				fprintf(stderr, "Error: %s requires an argument\n", arg);
				usage(argv[0]);
			}
			g_retries = atoi(argv[++i]); //update global, skip next arg
		}

		//check for -s or -sleeptime flag
		else if (strcmp(arg, "-s") == 0 || strcmp(arg, "sleeptime") == 0)
		{
			if (i + 1 >= argc)
			{
				fprintf(stderr, "Error: %s requires an argument\n", arg);
				usage(argv[0]);
			}
			g_sleeptime = atoi(argv[++i]);
			if (g_sleeptime < 1)
			{
				g_sleeptime = 1; //minimum 1 second
			}
		}

		//check for -l or -locktimeout flag
		else if (strcmp(arg, "-l") == 0 || strcmp(arg, "-locktimeout") == 0)
		{
			if (i + 1 >= argc)
			{
				fprintf(stderr, "Error: %s requires an argument\n", arg);
				usage(argv[0]);
			}

			g_locktimeout = atoi(argv[++i]);
		}

		//check for -! flag (invert exit status)
		else if (strcmp(arg, "-!") == 0)
		{
			g_invert = 1;
		}

		//check for -ml flag (suspend mode)
		else if (strcmp(arg, "-ml") == 0)
		{
			g_suspend = 1;
		}

		//not a flag - must be a lockfile name
		else
		{
			lockfiles[lockfiles_count++] = arg;
		}
	}

	if (lockfiles_count == 0)
	{
		fprintf(stderr, "Error: No lockfiles specified\n");
		usage(argv[0]);
	}

	//try to acquire all lock files in order
	for (i = 0; i < lockfiles_count; i++)
	{
		if (acquire_lock(lockfiles[i]) == -1)
		{//failed to acquire this lock

			//remove all locks created so far (cleanup)
			remove_locks(lockfiles, i);

			//determine exit status based on -! flag
			int exit_status;
			if (g_invert && errno == EEXIST)
			{
				// -! flag: invert only if lock exists
				exit_status = EXIT_SUCCESS;
			}
			else
			{
				//real failure or -! not set
				exit_status = EXIT_FAILURE;
			}

			free(lockfiles);
			exit(exit_status);
		}
	}

	//all locks acquired successfully
	free(lockfiles);

	//apply inversion if requested
	int exit_status = g_invert ? EXIT_FAILURE : EXIT_SUCCESS;
	exit(exit_status);
}





