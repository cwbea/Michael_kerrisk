#include <stdio.h>
#include <unistd.h>
#include <limits.h>

int main()
{
	char buffer[PATH_MAX];

	if (getcwd(buffer, sizeof(buffer)) != NULL)
	{
		printf("Starting directory: %s\n", buffer);
	}
	else
	{
		perror("getcwd error");
		return 1;
	}

	if (chdir("/tmp") == 0)
	{
		printf("Changed directory to /tmp successfully.\n");
	}
	else
	{
		perror("chdir error");
		return 1;
	}

	if (getcwd(buffer, sizeof(buffer)) != NULL)
	{
		printf("New directory: %s\n", buffer);
	}
	else
	{
		perror("getcwd error");
		return 1;
	}

	return 0;
}
