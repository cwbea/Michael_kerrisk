#define _XOPEN_SOURCE
#include <time.h>
#include <locale.h>
#include "hdr.h"

#define STRING_BUFFER_SIZE 1000

int main(int argc, char *argv[])
{
	struct tm brokenDownTime;
	char outputBuffer[STRING_BUFFER_SIZE];
	char *outputFormat;

	if (argc < 3 || strcmp(argv[1], "--help") == 0)
		usageErr("%s input-date-time in-format [out-format]\n", argv[0]);

	if (setlocale(LC_ALL, "") == NULL)
		errExit("setlocale");

	memset(&brokenDownTime, 0, sizeof(struct tm));

	if (strptime(argv[1], argv[2], &brokenDownTime) == NULL)
		fatal("strptime");

	brokenDownTime.tm_isdst = -1;

	printf("Calendar time (seconds since Epoch): %ld\n", (long)mktime(&brokenDownTime));

	outputFormat = (argc > 3) ? argv[3] : "%H:%M:%S %A, %d %B %Y %Z";

	if (strftime(outputBuffer, STRING_BUFFER_SIZE, outputFormat, &brokenDownTime) == 0)
		fatal("strftime returned 0");

	printf("strftime() yields: %s\n", outputBuffer);

	exit(EXIT_SUCCESS);
}
