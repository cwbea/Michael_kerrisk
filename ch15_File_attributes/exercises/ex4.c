#define _GNU_SOURCE
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>

int eaccess(const char *path, int mode)
{
	struct stat sb;
	if (stat(path, &sb) == -1)
	{
		return -1;
	}

	if (mode == F_OK)
		return 0;

	uid_t euid = geteuid();
	gid_t egid = getegid();

	if (euid == 0)
	{
		if ((mode & (R_OK | W_OK)) != 0)
			return 0;

		if ((mode & X_OK) != 0 &&
				(sb.st_mode & (S_IXUSR | S_IXGRP | S_IXOTH)) != 0)
			return 0;

		errno = EACCES;
		return -1;
	}

	if (euid == sb.st_uid)
	{
		if ((mode & R_OK) && !(sb.st_mode & S_IRUSR)) goto deny;
		
		if ((mode & W_OK) && !(sb.st_mode & S_IWUSR)) goto deny;

		if ((mode & X_OK) && !(sb.st_mode & S_IXUSR)) goto deny;

		return 0;
	}

	if (egid == sb.st_gid)
	{
		if ((mode & R_OK) && !(sb.st_mode & S_IGRP)) goto deny;

		if ((mode & W_OK) && !(sb.st_mode & S_IWGRP)) goto deny;

		if ((mode & X_OK) && !(sb.st_mode & S_IXGRP)) goto deny;

		return 0;
	}

	if ((mode & R_OK) && !(sb.st_mode & S_IROTH)) goto deny;
	if ((mode & W_OK) && !(sb.st_mode & S_IWOTH)) goto deny;
	if ((mode & X_OK) && !(sb.st_mode & S_IXOTH)) goto deny;

	return 0;

deny:
	errno = EACCES;
	return -1;
}



