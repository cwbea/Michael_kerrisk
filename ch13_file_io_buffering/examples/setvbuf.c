#include <stdio.h>

int main()
{
	FILE *fp = fopen("file.txt", "w");

	char buf[1024];
	setvbuf(fp, buf, _IOFBF, sizeof(buf));

	fprintf(fp, "Hello, world!\n");
	fclose(fp);
	return 0;
}
