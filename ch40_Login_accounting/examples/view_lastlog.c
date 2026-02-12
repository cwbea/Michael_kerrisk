#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <pwd.h>
#include <errno.h>
#include <time.h>
#include <paths.h>
#include <lastlog.h>

//searches user database (/etc/passwd) for given username
uid_t uid_from_name(const char *name)
{
	struct passwd *pwd;

	pwd = getpwnam(name);
	if (pwd == NULL)
		return (uid_t) -1;

	return pwd->pw_uid;
}



int main(int argc, char *argv[])
{
	//open the lastlog file safely
	struct lastlog llog;
	int fd;
	int j;

	if (argc < 2)
	{
		fprintf(stderr, "Usage: %s [username...]\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	fd = open(_PATH_LASTLOG, O_RDONLY);
	if (fd == -1)
	{
		perror("open");
		exit(EXIT_FAILURE);
	}

	

	//look up each username and move the file pointer
	for (j = 1; j < argc; j++)
	{
		uid_t uid = uid_from_name(argv[j]);
		if (uid == (uid_t)-1)
		{
			printf("No such user: %s\n", argv[j]);
			continue;
		}

		if (lseek(fd, uid * sizeof(struct lastlog), SEEK_SET) == -1)
		{
			perror("lseek");
			continue;
		}
	

		//read the user's record from the file
		ssize_t num_read = read(fd, &llog, sizeof(struct lastlog));
		if (num_read <= 0)
		{
			printf("read failed for %s\n", argv[j]);
			continue;
		}

		//display the last login info
		printf("%-8.8s %-6.6s %-20.20s %s", 
			argv[j], llog.ll_line, llog.ll_host,
			ctime((time_t *)&llog.ll_time));
	}


	close(fd);
	return EXIT_SUCCESS;
}


