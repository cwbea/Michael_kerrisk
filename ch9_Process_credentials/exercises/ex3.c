#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pwd.h>
#include <grp.h>
#include <unistd.h>
#include <limits.h>

int my_initgroups(const char *user, gid_t gid)
{
	gid_t groups[NGROUPS_MAX];
	int ngroups = 0;
	groups[ngroups++] = gid;

	setgrent();

	struct group* grp;

	while ((grp = getgrent()) != NULL)
	{
		char **mem;
		for (mem = grp->gr_mem; *mem != NULL; mem++)
		{
			if (strcmp(*mem, user) == 0)
			{
				groups[ngroups++] = grp->gr_gid;

				if (ngroups >= NGROUPS_MAX)
				{
					break;
				}
			}
		}
	}

	endgrent();

	if (setgroups(ngroups, groups) == -1)
	{
		perror("setgroups");
		return -1;
	}

	return 0;
}


int main(int argc, char *argv[])
{
	if (argc < 2)
	{
		fprintf(stderr, "Usage: %s username\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	struct passwd *pwd = getpwnam(argv[1]);
	if (pwd == NULL)
	{
		perror("getpwnam");
		exit(EXIT_FAILURE);
	}

	if (my_initgroups(argv[1], pwd->pw_gid) == -1)
	{
		fprintf(stderr, "my_initgroups failed\n");
		exit(EXIT_FAILURE);
	}

	printf("Supplementary groups for user '%s'successfully set!\n", argv[1]);

	return 0;
}

