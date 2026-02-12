#include <gnu/libc-version.h>
#include <stdio.h>

int main()
{
	const char *version = gnu_get_libc_version();
	printf("GNU C Library version: %s\n", version);

	return 0;
}
