#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/xattr.h>
#include <sys/types.h>

int main()
{
	const char *filename = "tfile";
	const char *attr_name = "user.x";
	const char *attr_value = "The past is not dead";

	if (setxattr(filename, attr_name, attr_value, strlen(attr_value), 0) == -1)
	{
		perror("setxattr");
		exit(EXIT_FAILURE);
	}

	printf("Set attribute %s = \"%s\"\n", attr_name, attr_value);

	char buf[1024];

	ssize_t len = getxattr(filename, attr_name, buf, sizeof(buf));
	if (len == -1)
	{
		perror("getxattr");
		exit(EXIT_FAILURE);
	}

	buf[len] = '\0';

	printf("Got attribute %s = \"%s\"\n", attr_name, buf);

	char list[1024];

	ssize_t list_len = listxattr(filename, list, sizeof(list));
	if (list_len == -1)
	{
		perror("listxattr");
		exit(EXIT_FAILURE);
	}

	printf("Attributes on %s:\n", filename);

	for (ssize_t i = 0; i < list_len; i+=strlen(&list[i]) + 1)
	{
		printf("  %s\n", &list[i]);
	}

	if (removexattr(filename, attr_name) == -1)
	{
		perror("removexattr");
		exit(EXIT_FAILURE);
	}

	printf("Removed attribute %s\n", attr_name);

	return 0;
}

	

