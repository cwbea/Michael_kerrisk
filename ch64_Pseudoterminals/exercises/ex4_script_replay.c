#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include <unistd.h>
#include "tlpi_hdr.h"

#define MAX_LINE 4096

static void sleepMillis(long long millis)
{
	struct timespec ts;
	ts.tv_sec = millis / 1000;
	ts.tv_nsec = (millis % 1000) * 1000000;

	if (nanosleep(&ts, NULL) == -1)
		errExit("nanosleep");
}

//unescape string and write to output
static void writeUnescaped(const char *str)
{
	size_t i;

	size_t len = strlen(str);

	for (i = 0; i < len; i++)
	{
		if (str[i] == '\\' && i + 1 < len)
		{
			if (str[i + 1] == 'n')
			{
				putchar('\n');
				i++;
			}
			
			else if (str[i + 1] == '\\')
			{
				putchar('\\');
				i++;
			}

			else
			{
				putchar(str[i]);
			}
		}
		else
		{
			putchar(str[i]);
		}
	}

	fflush(stdout);
}


int main(int argc, char *argv[])
{
	FILE *fp;
	char line[MAX_LINE];
	char *timestampStr;
	char *content;
	long long currentTimestamp;
	long long previousTimestamp = 0;
	long long delay;

	if (argc != 2)
	{
		fprintf(stderr, "Usage: %s <typescript.timed>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	fp = fopen(argv[1], "r");
	if (fp == NULL)
		errExit("fopen");

	while (fgets(line, sizeof(line), fp) != NULL)
	{
		line[strcspn(line, "\n")] = '\0';
		
		timestampStr = strtok(line, " ");
		if (timestampStr == NULL)
			continue;

		currentTimestamp = atoll(timestampStr);

		content = strtok(NULL, "");
		if (content == NULL)
			content = "";

		delay = currentTimestamp - previousTimestamp;

		if (previousTimestamp > 0 && delay > 0)
			sleepMillis(delay);

		writeUnescaped(content);

		previousTimestamp = currentTimestamp;
	}

	if (ferror(fp))
		errExit("fgets");

	if (fclose(fp) == EOF)
		errExit("fclose");

	exit(EXIT_SUCCESS);
}



