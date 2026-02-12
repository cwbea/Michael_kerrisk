#include <stdio.h>
#include <unistd.h>

int main()
{
	FILE  *fp = fopen("example.txt", "w");
	if (fp == NULL)
	{
		perror("fopen");
		return 1;
	}

	fprintf(fp, "Hello, linux!\n");
	fflush(fp);
	sync();

	fclose(fp);
	printf("Data written and synced to disk.\n");
	return 0;
}
