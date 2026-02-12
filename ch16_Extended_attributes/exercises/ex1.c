#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/xattr.h>
#include <string.h>

int main(int argc, char *argv[])
{
	if (argc != 4)
	{
		fprintf(stderr, "Usage: %s <filename> <xattr_name> <xattr_value>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	const char *filename = argv[1];
	const char *attrname = argv[2];
	const char *attrvalue = argv[3];
	ssize_t attrsize = strlen(attrvalue);

	if (setxattr(filename, attrname, attrvalue, attrsize, 0) == -1)
	{
		perror("setxattr");
		exit(EXIT_FAILURE);
	}

	printf("Extended attribute '%s' set on file '%s' with value '%s'\n", attrname, filename,
			attrvalue);

	exit(EXIT_SUCCESS);
}
