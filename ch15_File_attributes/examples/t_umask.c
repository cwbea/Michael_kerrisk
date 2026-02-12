#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include "error_functions.h"

#define MYFILE "myfile"
#define MYDIR "mydir"

#define FILE_PERMS (S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP)

#define DIR_PERMS (S_IRWXU | S_IRWXG | S_IRWXO)

#define UMASK_SETTING (S_IWGRP | S_IXGRP | S_IWOTH | S_IXOTH)


void filePermStr(mode_t mode, char *str)
{
	str[0] = (mode & S_IRUSR) ? 'r' : '-';
	str[1] = (mode & S_IWUSR) ? 'w' : '-';
	str[2] = (mode & S_IXUSR) ? 'x' : '-';

	str[3] = (mode & S_IRGRP) ? 'r' : '-';
	str[4] = (mode & S_IWGRP) ? 'w' : '-';
	str[5] = (mode & S_IXGRP) ? 'x' : '-';

	str[6] = (mode & S_IROTH) ? 'r' : '-';
	str[7] = (mode & S_IWOTH) ? 'w' : '-';
	str[8] = (mode & S_IXOTH) ? 'x' : '-';

	str[9] = '\0';
}


int main(void)
{
	int fd;
	struct stat sb;
	mode_t u;
	char perms[10];

	umask(UMASK_SETTING);

	fd = open(MYFILE, O_RDWR | O_CREAT | O_EXCL, FILE_PERMS);
	if (fd == -1)
		errExit("open MYFILE");

	if (mkdir(MYDIR, DIR_PERMS) == -1)
		errExit("mkdir MYDIR");

	u = umask(0);

	if (stat(MYFILE, &sb) == -1)
		errExit("stat MYFILE");

	filePermStr(FILE_PERMS, perms);
	printf("Requested file perms: %s\n", perms);

	filePermStr(u, perms);
	printf("Process umask: %s\n", perms);

	filePermStr(sb.st_mode, perms);
	printf("Actual file perms: %s\n\n", perms);

	if (stat(MYDIR, &sb) == -1)
		errExit("stat MYDIR");

	filePermStr(DIR_PERMS, perms);
	printf("Requested dir perms: %s\n", perms);

	filePermStr(u, perms);
	printf("Process umask: %s\n", perms);

	filePermStr(sb.st_mode, perms);
	printf("Actual dir perms: %s\n", perms);

	if (unlink(MYFILE) == -1)
		perror("unlink MYFILE");

	if (rmdir(MYDIR) == -1)
		perror("rmdir MYDIR");

	exit(EXIT_SUCCESS);
}


	


