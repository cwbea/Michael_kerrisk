#include <unistd.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdio.h>

extern char **environ;

int my_execlp(const char *file, const char *arg, ...)
{
	va_list ap;
	int argc = 0;
	char *argp;
	char **argv;
	char *pathEnv;
	char *pathCopy;
	char *dir;
	char fullPath[1024];

	va_start(ap, arg);
	argc = 1;

	while ((argp = va_arg(ap, char *)) != NULL)
	{
		argc++;
	}
	va_end(ap);

	argv = malloc((argc + 1) * sizeof(char *));
	if (argv == NULL)
		return -1;

	va_start(ap, arg);
	argv[0] = (char *)arg;
	for (int i = 1; i < argc; i++)
	{
		argv[i] = va_arg(ap, char *);
	}
	va_end(ap);
	argv[argc] = NULL;

	if (strchr(file, '/'))
	{
		execve(file, argv, environ);
		free(argv);
		return -1;
	}

	pathEnv = getenv("PATH");
	if (pathEnv == NULL)
		pathEnv = "/bin:/usr/bin";

	pathCopy = strdup(pathEnv);
	if (pathCopy == NULL)
	{
		free(argv);
		return -1;
	}

	dir = strtok(pathCopy, ":");
	while (dir != NULL)
	{
		snprintf(fullPath, sizeof(fullPath), "%s/%s", dir, file);

		execve(fullPath, argv, environ);

		dir = strtok(NULL, ":");
	}

	free(pathCopy);
	free(argv);
	return -1;
}


