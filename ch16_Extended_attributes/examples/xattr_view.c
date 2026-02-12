#include <sys/xattr.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define XATTR_SIZE 10000

static void usageError(char *programName)
{
	fprintf(stderr, "Usage: %s [-X] file...\n", programName);
	exit(EXIT_FAILURE);
}


int main(int argc, char *argv[])
{
	char attributeList[XATTR_SIZE];
	char attributeValue[XATTR_SIZE];
	ssize_t listLength;
	ssize_t valueLength;
	int nameOffset;
	int fileIndex;
	int valueIndex;
	int option;
	int hexDisplay;

	hexDisplay = 0;

	while ((option = getopt(argc, argv, "x")) != -1)
	{
		switch (option)
		{
			case 'x':
				hexDisplay = 1;
				break;

			case '?':
				usageError(argv[0]);
		}
	}

	if (optind >= argc)
		usageError(argv[0]);

	for (fileIndex = optind; fileIndex < argc; fileIndex++)
	{
		listLength = listxattr(argv[fileIndex], attributeList, XATTR_SIZE);

		if (listLength == -1)
		{
			perror("listxattr");
			exit(EXIT_FAILURE);
		}

		printf("%s:\n", argv[fileIndex]);

		for (nameOffset = 0; nameOffset  < listLength; 
				nameOffset += strlen(&attributeList[nameOffset]) + 1)
		{
			printf("name=%s; ", &attributeList[nameOffset]);

			valueLength = getxattr(argv[fileIndex], &attributeList[nameOffset],
					attributeValue, XATTR_SIZE);

			if (valueLength == -1)
			{
				printf("couldn't get value");
			}

			else if (!hexDisplay)
			{
				printf("value=%.*s", (int)valueLength, attributeValue);
			}						
				
			else
			{
				printf("value=");
				for (valueIndex = 0; valueIndex < valueLength; valueIndex++)
					printf("%02x ", (unsigned int) attributeValue[valueIndex]);
			}

			printf("\n");
		}

		printf("\n");
	}

	exit(EXIT_SUCCESS);
}





