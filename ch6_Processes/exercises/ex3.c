#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern char **environ;


int my_setenv(const char *name, const char *value, int overwrite)
{
	char *envStr;
	size_t len;

	if (name ==  NULL || name[0] == '\0' || strchr(name, '=') != NULL)
	{
		return -1;
	}

	if (!overwrite && getenv(name) != NULL)
	{
		return 0;
	}

	len = strlen(name) + strlen(value) + 2;
	envStr = malloc(len);
	if (!envStr)
	{
		return -1;
	}

	snprintf(envStr, len, "%s=%s", name, value);

	if (putenv(envStr) != 0)
	{
		free(envStr);
		return -1;
	}

	return 0;
}


int my_unsetenv(const char *name)
{
	int i, j;
	size_t len;

	if (name == NULL || name[0] == '\0' || strchr(name, '=') != NULL)
	{
		return -1;
	}

	len = strlen(name);

	for (i = 0; environ[i] != NULL;)
	{
		if (strncmp(environ[i], name, len) == 0 && environ[i][len] == '=')
		{
			for (j = i; environ[j] != NULL; j++)
			{
				environ[j] = environ[j + 1];
			}
		}
		else
		{
			i++;
		}
	}

	return 0;
}

int main()
{
	printf("Before setenv: TESTVAR = %s\n", getenv("TESTVAR"));

	my_setenv("TESTVAR", "123", 1);
	printf("After setenv: TESTVAR = %s\n", getenv("TESTVAR"));

	my_setenv("TESTVAR", "456", 0);
	printf("After setenv overwrite=0: TESTVAR = %s\n", getenv("TESTVAR"));

	my_setenv("TESTVAR", "789", 1);
	printf("After setenv overwrite=1: TESTVAR = %s\n", getenv("TESTVAR"));

	putenv("TESTVAR=duplicate");

	printf("Before unsetenv: TESTVAR = %s\n", getenv("TESTVAR"));
	my_unsetenv("TESTVAR");
	printf("After unsetenv: TESTVAR = %s\n", getenv("TESTVAR"));

	return 0;
}



	

