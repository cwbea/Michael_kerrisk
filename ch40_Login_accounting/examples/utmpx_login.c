#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <utmpx.h>
#include <time.h>
#include <paths.h>
#include <errno.h>

int main(int argc, char *argv[])
{
	if (argc < 2 || strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s username [sleep-time]\n", argv[0]);
		return EXIT_FAILURE;
	}

	//initialise struct utmpx
	struct utmpx ut;
	memset(&ut, 0, sizeof(ut));
	ut.ut_type = USER_PROCESS;
	strncpy(ut.ut_user, argv[1], sizeof(ut.ut_user));

	ut.ut_pid = getpid();

	//add timestamp
	if (time((time_t *)&ut.ut_tv.tv_sec) == -1)
	{
		perror("time");
		exit(EXIT_FAILURE);
	}

	//identify terminal device
	char *devName = ttyname(STDIN_FILENO);
	if (devName == NULL)
	{
		perror("ttyname");
		exit(EXIT_FAILURE);
	}

	if (strlen(devName) <= 8)
	{
		fprintf(stderr, "Terminal name too short: %s\n", devName);
		exit(EXIT_FAILURE);
	}

	strncpy(ut.ut_line, devName + 5, sizeof(ut.ut_line));
	strncpy(ut.ut_id, devName + 8, sizeof(ut.ut_id));

	//write login record to utmp and wtmp
	setutxent();

	if (pututxline(&ut) == NULL)
	{
		perror("pututxline");
		exit(EXIT_FAILURE);
	}
	
	updwtmpx(_PATH_WTMP, &ut);

	printf("Login record written for user '%s' on %s\n", ut.ut_user, ut.ut_line);

	int sleepTime = (argc > 2) ? atoi(argv[2]) : 15;
	printf("Sleeping for %d seconds...check utmp/wtmp now.\n", sleepTime);
	sleep(sleepTime);

	//create logout record
	ut.ut_type = DEAD_PROCESS;
	time((time_t *)&ut.ut_tv.tv_sec);
	memset(&ut.ut_user, 0, sizeof(ut.ut_user));

	printf("Creating logout entries in utmp and wtmp...\n");

	setutxent();
	if (pututxline(&ut) == NULL)
	{
		perror("pututxline");
		exit(EXIT_FAILURE);
	}

	updwtmpx(_PATH_WTMP, &ut);
	endutxent();

	printf("Logout complete.\n");
	
	return EXIT_SUCCESS;
}

