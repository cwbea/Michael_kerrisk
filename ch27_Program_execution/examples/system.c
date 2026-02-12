#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <errno.h>


int system(const char *command)
{
	sigset_t blockMask, origMask;
	struct sigaction saIgnore, saOrigQuit, saOrigInt, saDefault;
	pid_t childPid;
	int status;
	int savedErrno;

	if (command == NULL)
		return system(":") == 0;

	//block SIGCHLD, so we dont miss signal when child exits, save origmask
	sigemptyset(&blockMask);
	sigaddset(&blockMask, SIGCHLD);
	sigprocmask(SIG_BLOCK, &blockMask, &origMask);

	//ignore SIGINT and SIGQUIT in parent
	saIgnore.sa_handler = SIG_IGN;
	saIgnore.sa_flags = 0;
	sigemptyset(&saIgnore.sa_mask);
	sigaction(SIGINT, &saIgnore, &saOrigInt);
	sigaction(SIGQUIT, &saIgnore, &saOrigQuit);

	//Create child process
	switch (childPid = fork())
	{
		case -1:
			status = -1;
			break;

		case 0:
			//reset to default action
			saDefault.sa_handler = SIG_DFL;
			saDefault.sa_flags = 0;
			sigemptyset(&saDefault.sa_mask);
			
		//if parent's original SIGINT/SIGQUIT wasn't ignored, restore default in child
			if (saOrigInt.sa_handler != SIG_IGN)
				sigaction(SIGINT, &saDefault, NULL);

			if (saOrigQuit.sa_handler != SIG_IGN)
				sigaction(SIGQUIT, &saDefault, NULL);

			//unblock signals in child (restore mask)
			sigprocmask(SIG_SETMASK, &origMask, NULL);

			//Replace child process with the shell to run command
			execl("/bin/sh", "sh", "-c", command, (char *) NULL);

			_exit(127);

		default:
			while (waitpid(childPid, &status, 0) == -1)
			{
				if (errno != EINTR)
				{
					status = -1;
					break;
				}
			}
			break;
	}

	savedErrno = errno;  //save errno, so succeding operations dont overwrite it

	//Restore original signal mask and handlers
	sigprocmask(SIG_SETMASK, &origMask, NULL);
	sigaction(SIGINT, &saOrigInt, NULL);
	sigaction(SIGQUIT, &saOrigQuit, NULL);

	errno = savedErrno;

	return status;
}


