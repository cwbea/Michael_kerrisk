#define _GNU_SOURCE
#include <pwd.h>
#include <stdlib.h>
#include <stdio.h>
#include <lastlog.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>
#include <utmpx.h>
#include <paths.h>
#include <sys/stat.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

int main(int argc, char *argv[])
{
	if (argc < 2 || strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s username [sleep-time]\n", argv[0]);
		return EXIT_FAILURE;
	}

	//find target user's UID
	struct passwd *pw = getpwnam(argv[1]);
	if (pw == NULL)
	{
		fprintf(stderr, "No such user: %s\n", argv[1]);
		exit(EXIT_FAILURE);
	}

	uid_t target_uid = pw->pw_uid;

	//initialize utmpx record
	struct utmpx ut;
	memset(&ut, 0, sizeof(ut));
	ut.ut_type = USER_PROCESS;
	strncpy(ut.ut_user, argv[1], sizeof(ut.ut_user));
	ut.ut_pid = getpid();

	if (time((time_t *)&ut.ut_tv.tv_sec) == -1)
	{
		perror("time");
		exit(EXIT_FAILURE);
	}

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


	//prepare lastlog record
	struct lastlog ll;
	memset(&ll, 0, sizeof(ll));
	
	ll.ll_time = time(NULL);
	strncpy(ll.ll_line, ut.ut_line, sizeof(ll.ll_line));
	strncpy(ll.ll_host,"localhost", sizeof(ll.ll_host));

	//open and check the /var/log/lastlog
	int fd = open(_PATH_LASTLOG, O_RDWR | O_CREAT, S_IRUSR | S_IWUSR);
	if (fd == -1)
	{
		if (errno == EACCES)
			fprintf(stderr, "Permission denied: try running as root\n");
		else
			perror("open lastlog");
		exit(EXIT_FAILURE);
	}


	//move file pointer to correct record position
	off_t offset = (off_t)target_uid * sizeof(struct lastlog);
	
	if (lseek(fd, offset, SEEK_SET) == -1)
	{
		perror("lseek lastlog");
		close(fd);
		exit(EXIT_FAILURE);
	}

	//write the lastlog record
	if (write(fd, &ll, sizeof(ll)) != sizeof(ll))
	{
		perror("write lastlog");
		close(fd);
		exit(EXIT_FAILURE);
	}

	close(fd);
	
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
	printf("Sleeping for %d seconds... check utmp/wtmp/lastlog now.\n", sleepTime);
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

