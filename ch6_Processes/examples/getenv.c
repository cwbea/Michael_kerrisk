#include <stdio.h>
#include <stdlib.h>

int main()
{
	char *home_dir = getenv("HOME");

	if (home_dir != NULL)
	{
		printf("Your home directory is: %s\n", home_dir);
	}
	else
	{
		printf("The home enviroment variable is not set.\n");
	}

	return 0;
}
