#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <utmp.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

void my_login(const char *username, const char *tty)
{
	struct utmp entry;
	memset(&entry, 0, sizeof(entry));

	strncpy(entry.ut_user, username, sizeof(entry.ut_user));
	strncpy(entry.ut_line, tty, sizeof(entry.ut_line));
	entry.ut_tv.tv_sec = time(NULL);

	int fd = open(_PATH_UTMP, O_WRONLY | O_APPEND);
	if (fd == -1)
	{
		perror("open utmp");
		return;
	}

	if (write(fd, &entry, sizeof(entry)) != sizeof(entry))
	{
		perror("write utmp");
		close(fd);
		return;
	}

	close(fd);

	updwtmp(_PATH_WTMP, &entry); //also record in wtmp
}

int my_logout(const char *tty)
{
	struct utmp entry;
	int fd = open(_PATH_UTMP, O_RDWR);
	if (fd == -1)
	{
		perror("open utmp");
		return 0;
	}

	while (read(fd, &entry, sizeof(entry)) ==  sizeof(entry))
	{
		if (strncmp(entry.ut_line, tty, sizeof(entry.ut_line)) == 0)
		{
			memset(&entry.ut_user, 0, sizeof(entry.ut_user));
			entry.ut_type = DEAD_PROCESS;
			entry.ut_tv.tv_sec = time(NULL);
			
			//move file pointer back one record
			lseek(fd, -sizeof(entry), SEEK_CUR);

			//overwrite with updated record
			write(fd, &entry, sizeof(entry));
			close(fd);

			updwtmp(_PATH_WTMP, &entry); //record logout in wtmp
			return 1;
		}
	}

	close(fd);
	return 0;
}

//wrapper function can be called for either a login or logout event
void my_logwtmp(const char *line, const char *name, const char *host)
{
	struct utmp entry;
	memset(&entry, 0, sizeof(entry));

	strncpy(entry.ut_line, line, sizeof(entry.ut_line));
	strncpy(entry.ut_user, name, sizeof(entry.ut_user));
	strncpy(entry.ut_host, host, sizeof(entry.ut_host));
	entry.ut_tv.tv_sec = time(NULL);

	updwtmp(_PATH_WTMP, &entry);
}


int main(int argc, char *argv[])
{
	if (argc < 3)
	{
		fprintf(stderr, "Usage: %s <login|logout> <tty>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	if (strcmp(argv[1], "login") == 0)
	{
		my_login(" cwbea", argv[2]);
	}
	else if (strcmp(argv[1], "logout") == 0)
	{
		my_logout(argv[2]);
	}
	else
	{
		fprintf(stderr, "Unknown command %s\n", argv[1]);
	}

	exit(EXIT_SUCCESS);
}

