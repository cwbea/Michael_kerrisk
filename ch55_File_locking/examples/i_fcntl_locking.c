#include <sys/stat.h>
#include <fcntl.h>
#include "tlpi_hdr.h"

#define MAX_LINE 100	//max characters per input line
			
static void displayCmdFmt(void)
{
	printf("\n	Format: cmd lock start length [whence]\n\n");
	printf("	'cmd is 'g' (GETLK), 's' (SETLK), or 'w' (SETLKW)\n");
	printf("	'lock is 'r' (READ), 'w' (WRITE), or 'u' (UNLOCK)\n");
	printf("	'start' and 'length' specify byte range to lock\n");
	printf("	'whence' is (SEEK_SET, default), 'c' (SEEK_CUR),"
		        "or 'e' (SEEK_END)\n\n");
}

int main(int argc, char *argv[])
{
	int fd, numRead, cmd, status;
	char lock, cmdCh, whence, line[MAX_LINE];
	struct flock fl;
	long long len, st;

	if (argc != 2 || strcmp(argv[1], "--help") == 0)
		usageErr("%s file\n", argv[0]);

	fd = open(argv[1], O_RDWR);
	if (fd == -1)
		errExit("open (%s)", argv[1]);

	printf("Enter ? for help\n");

	for (;;)
	{
		printf("PID=%ld> ", (long) getpid());
		fflush(stdout);

		//read cmd line from user
		if (fgets(line, MAX_LINE, stdin) == NULL)
			exit(EXIT_SUCCESS);	//EOF encountered, exit normally

		line[strlen(line) - 1] = '\0';

		if (*line == '\0')
			continue; 	//skip blank lines

		if (line[0] == '?')
		{
			displayCmdFmt();
			continue;
		}

		//set default value before parsing
		whence = 's';

		//parse cmd line into components
		numRead = sscanf(line, "%c %c %lld %lld %c", 
				&cmdCh, &lock, &st, &len, &whence);

		//copy parsed values to flock structure
		fl.l_start = st;	//starting bytes offset
		fl.l_len = len;		//number of bytes to lock

		//validate parsed input
		if (numRead < 4 || strchr("gsw", cmdCh) == NULL || 
		    strchr("rwu", lock) == NULL || strchr("sce", whence) == NULL)
		{
			printf("Invalid command!\n");
			continue;	//re-prompt for valid input
		}

		//convert user's cmd character to fcntl cmd constant
		cmd = (cmdCh == 'g') ? F_GETLK : (cmdCh == 's') ? F_SETLK : F_SETLKW;

		//convert user's lock character to lock type constant
		fl.l_type = (lock == 'r') ? F_RDLCK : (lock == 'w') ? F_WRLCK : F_UNLCK;

		//convert user's whence character to offset reference constant
		fl.l_whence = (whence == 'c') ? SEEK_CUR : (whence == 'e') ? SEEK_END : 
			      SEEK_SET;

		//perform the fcntl operation
		status = fcntl(fd, cmd, &fl);

		//handle results based on cmd type
		if (cmd == F_GETLK)
		{
			//F_GETFLK: check if lock can be placed
			if (status == -1)
			{
				errMsg("fcntl - F_GETLK");
			}
			else
			{
				if (fl.l_type == F_UNLCK)
					printf("[PID=%ld] lock can be placed\n", 
						(long) getpid());
				else
					//another process holds a conflicting lock
					printf("[PID=%ld] denied by %s lock on %lld:%lld "
					       "(held by PID %ld)\n", (long) getpid(),
					       (fl.l_type == F_RDLCK) ? "READ" : "WRITE",
					       (long long) fl.l_start,
					       (long long) fl.l_len, (long) fl.l_pid);
			}
		}
		else
		{
			if (status == 0)
				printf("[PID=%ld] %s\n", (long) getpid(),
					(lock == 'u') ? "unlocked" : "got lock");
				
			else if (errno == EAGAIN || errno == EACCES)
			//F_SETLK failed because lock unavailable
				printf("[PID=%ld] failed (incompatible lock)\n",
					(long) getpid());

			else if (errno == EDEADLK)
			//F_SETLKW detected deadlock situation
				printf("[PID=%ld] failed (deadlock)\n", (long) getpid());

			else
				errMsg("fnctl - SETLK(W)");
		}
	}
}
			
		
	

				




