#include <pwd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

struct passwd *my_getpwnam(const char *name)
{
	struct passwd *pwd;
	setpwent();
	while ((pwd = getpwent()) != NULL)
	{
		if (strcmp(pwd->pw_name, name) == 0)
		{
			endpwent();
			return pwd;
		}
	}

	endpwent();
	return NULL;
}

int main(void)
{
	const char *user = "root";
	struct passwd *pw_entry;

	pw_entry = my_getpwnam(user);

	if (pw_entry == NULL)
	{
		printf("User '%s' not found\n:", user);
		exit(EXIT_FAILURE);
	}

	printf("User found: %s\n", pw_entry->pw_name);
	printf("UID: %ld\n", (long) pw_entry->pw_uid);
	printf("GID: %ld\n", (long) pw_entry->pw_gid);
	printf("Home directory: %s\n", pw_entry->pw_dir);
	printf("Shell: %s\n", pw_entry->pw_shell);

	return EXIT_SUCCESS;
}
