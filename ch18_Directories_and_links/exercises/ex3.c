#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include <sys/stat.h>

char *my_realPath(const char *path, char *resolved)
{
	if (resolved == NULL)
	{
		resolved = malloc(PATH_MAX);
		if (resolved == NULL)
		{
			return NULL;
		}
	}

	char temp[PATH_MAX];
	if (path[0] != '/')
	{
		if (getcwd(temp, sizeof(temp)) == NULL)
		{
			if (resolved != NULL && resolved != temp)
				free(resolved);
			return NULL;
		}
		strcat(temp, "/");
		strcat(temp, path);
	}
	else
	{
		strcpy(temp, path);
	}

	char result[PATH_MAX] = "";
	char *token;
	char *rest = temp;

	while ((token = strtok_r(rest, "/", &rest)))
	{
		if (strcmp(token, ".") == 0)
		{
			continue;
		}

		else if (strcmp(token, "..") == 0)
		{
			char *slash = strrchr(result, '/');
			if (slash != NULL)
			{
				*slash = '\0';
			}
		}
		else
		{
			strcat(result, "/");
			strcat(result, token);

			struct stat st;

			if (lstat(result, &st) == 0 && S_ISLNK(st.st_mode))
			{
				char linktarget[PATH_MAX];

				ssize_t len = readlink(result, linktarget, sizeof(linktarget) - 1);
				if (len >= 0)
				{
					linktarget[len] = '\0';

					if (linktarget[0] == '/')
					{
						strcpy(result, linktarget);
					}
					else
					{
						char *slash = strrchr(result, '/');
						if (slash != NULL)
						{
							*slash = '\0';
						}

						strcat(result, "/");
						strcat(result, linktarget);
					}

					rest = result;
					result[0] = '\0';
				}
			}
		}
	}

	if (strlen(result) == 0)
	{
		strcpy(resolved, "/");
	}
	else
	{
		strcpy(resolved, result);
	}

	return resolved;
}



int main(int argc, char *argv[])
{
	if (argc != 2)
	{
		printf("Usage: %s <path>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	char resolved[PATH_MAX];

	if (my_realPath(argv[1], resolved) == NULL)
	{
		perror("my_realpath");
		exit(EXIT_FAILURE);
	}

	printf("Canonical path: %s\n", resolved);

	return 0;
}


	


			


