#include <sys/stat.h>
#include <dirent.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <stdio.h>

int my_ttyname_r(int fd, char *buf, size_t buflen)
{
	struct stat fd_stat, dev_stat;
	DIR *dirp;
	struct dirent *entry;
	char tmp_path[256]; //key for thread safety, each thread has it's own stack

	if (buf == NULL || buflen == 0)
		return EINVAL;

	if (!isatty(fd))
		return ENOTTY;

	//fill fd_stat with metadata about fd
	//we need fd_stat.st_rdev which is device ID
	if (fstat(fd, &fd_stat) == -1)
		return errno;

	dirp = opendir("/dev/pts");
	if (dirp != NULL)
	{
		while ((entry = readdir(dirp)) != NULL)
		{
			if (strcmp(entry->d_name, ".") == 0 || 
			   strcmp(entry->d_name, "..") == 0)
				continue;

			int len = 
			snprintf(tmp_path, sizeof(tmp_path), "/dev/pts/%s", entry->d_name);
			if (len < 0 || (size_t)len >= sizeof(tmp_path))
				continue;
			
			if (stat(tmp_path, &dev_stat) == 0 &&
			    fd_stat.st_rdev == dev_stat.st_rdev)
			{
				//found a match! close directory before returning
				closedir(dirp);

				if ((size_t)len >= buflen)
					return ERANGE;

				strcpy(buf, tmp_path);

				return 0;
			}
		}

		closedir(dirp);
	}

	dirp = opendir("/dev");
	if (dirp == NULL)
		return errno;

	while ((entry = readdir(dirp)) != NULL)
	{
		if (strcmp(entry->d_name, ".") == 0 ||
		    strcmp(entry->d_name, "..") == 0)
			continue;

		int len = snprintf(tmp_path, sizeof(tmp_path), "/dev/%s", entry->d_name);
		if (len < 0 || (size_t)len >= sizeof(tmp_path))
			continue;

		if (stat(tmp_path, &dev_stat) == 0 && S_ISCHR(dev_stat.st_mode) &&
		    fd_stat.st_rdev == dev_stat.st_rdev)
		{
			closedir(dirp);

			if ((size_t)len >= buflen)
				return ERANGE;

			strcpy(buf, tmp_path);		

			return 0;
		}
	}

	closedir(dirp);

	return ENOENT;
}


int main(void)
{
	char tty_path[256];
	int ret;

	ret = my_ttyname_r(STDIN_FILENO, tty_path, sizeof(tty_path));
	
	if (ret == 0)
	{
		printf("Terminal device: %s\n", tty_path);
	}
	else
	{
		errno = ret;
		perror("my_ttyname_r failed");
	}

	exit(EXIT_SUCCESS);
}








