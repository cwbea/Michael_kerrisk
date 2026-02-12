#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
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

	if (chroot("/tmp") != 0)
	{
		perror("chroot error (need root?)");
		return 1;
	}

	if (chdir("/") != 0)
	{
		perror("chdir error after chroot");
		return 1;
	}

	if (getcwd(buffer, sizeof(buffer)) != NULL)
	{
		printf("Now inside chroot jail: %s\n", buffer);
	}
	else
	{
		perror("getcwd error");
		return 1;
	}

	int fd = open("/hello_in_jail.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd == -1)
	{
		perror("open inside jail failed");
	}
	else
	{
		printf("Successfully created /hello_in_jail.txt inside jail.\n");
		close(fd);
	}

	if (access("/etc/passwd", F_OK) == 0)
	{
		printf("Unexpected: could access /etc/passwd (jail escape?)\n");
	}
	else
	{
		perror("Accessing /etc/passwd failed (expected, jailed)");
	}

	return 0;
}
