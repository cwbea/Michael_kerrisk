#define _GNU_SOURCE
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <ctype.h>
#include <pwd.h>
#include <errno.h>


uid_t userIdFromName(const char *name)
{
	struct passwd *pwd;

	if (name == NULL || *name == '\0')
		return -1;

	pwd = getpwnam(name);
	if (pwd == NULL)
		return -1;

	return pwd->pw_uid;
}

int main(int argc, char *argv[])
{
	DIR *procDir;
	struct dirent *entry;
	uid_t targetUid;
	char line[256];
	char path[256];

	if (argc < 2)
	{
		fprintf(stderr, "Usage: %s <username>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	targetUid = userIdFromName(argv[1]);
	if (targetUid == (uid_t)-1)
	{
		fprintf(stderr, "No such user: %s\n", argv[1]);
		exit(EXIT_FAILURE);
	}

	procDir = opendir("/proc");
	if (procDir == NULL)
	{
		perror("opendir");
		exit(EXIT_FAILURE);
	}

	while ((entry = readdir(procDir)) != NULL)
	{
		if (!isdigit(entry->d_name[0]))
			continue;

		snprintf(path, sizeof(path), "/proc/%s/status", entry->d_name);

		FILE *statusFile = fopen(path, "r");
		if (statusFile == NULL)
			continue;

		char name[256] = "";
		uid_t uid = -1;

		while (fgets(line, sizeof(line), statusFile))
		{
			if (strncmp(line, "Name:", 5) == 0)
			{
				sscanf(line, "Name:\t%255s", name);
			}

			else if (strncmp(line, "Uid:", 4) == 0)
			{
				sscanf(line, "Uid:\t%u", &uid);
			}
		}

		fclose(statusFile);

		if (uid == targetUid)
		{
			printf("PID: %s, command: %s\n", entry->d_name, name);
		}
	}

	closedir(procDir);

	exit(EXIT_SUCCESS);
}




