#include <stdio.h>
#include <unistd.h>

int main()
{
	FILE *f = fopen("/etc/shadow", "r");
	if (f)
	{
		printf("Success: I can open /etc/shadow!\n");
		fclose(f);
	}
	else
	{
		perror("fopen");
	}

	return 0;
}
