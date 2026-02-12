#include <locale.h>
#include <time.h>
#include <sys/time.h>
#include "hdr.h"

#define SECONDS_IN_TROPICAL_YEAR (365.24219 * 24 * 60 * 60)

int main(void)
{
	time_t currentTime;
	struct tm *utcTimePtr, *localTimePtr;
	struct tm utcTimeStruct, localTimeStruct;
	struct timeval preciseTime;

	currentTime = time(NULL);

	printf("Seconds since the Epoc (1 Jan 1970): %ld", (long)currentTime);
	printf(" (about %6.3f years)\n", currentTime / SECONDS_IN_TROPICAL_YEAR);

	if (gettimeofday(&preciseTime, NULL) == -1)
		errExit("getTimeofday");

	printf("gettimeofday() returned %ld secs, %ld microsecs\n", (long)preciseTime.tv_sec,
			(long)preciseTime.tv_sec);

	utcTimePtr = gmtime(&currentTime);
	if (utcTimePtr == NULL)
		errExit("gmtime");

	utcTimeStruct = *utcTimePtr;

	printf("Broken down time by gmtime():\n");
	printf(" year=%d mon=%d mday=%d hour=%d min=%d sec=%d ",
			utcTimeStruct.tm_year + 1900,
			utcTimeStruct.tm_mon + 1,
			utcTimeStruct.tm_mday,
			utcTimeStruct.tm_hour,
			utcTimeStruct.tm_min,
			utcTimeStruct.tm_sec);
	printf("wday=%d yday=%d isdst=%d\n", utcTimeStruct.tm_wday, utcTimeStruct.tm_yday, 
			utcTimeStruct.tm_isdst);

	localTimePtr = localtime(&currentTime);
	if (localTimePtr == NULL)
		errExit("localtime");

	localTimeStruct = *localTimePtr;

	printf("Broken down by localtime():\n");
	printf(" year=%d mon=%d mday=%d hour=%d min=%d sec=%d ", 
			localTimeStruct.tm_year + 1900,
			localTimeStruct.tm_mon + 1,
			localTimeStruct.tm_mday,
			localTimeStruct.tm_hour,
			localTimeStruct.tm_min,
			localTimeStruct.tm_sec);
	printf("wday=%d yday=%d isdst=%d\n\n", localTimeStruct.tm_wday, localTimeStruct.tm_yday,
			localTimeStruct.tm_isdst);

	printf("asctime() formats the gmtime() value as: %s", asctime(&utcTimeStruct));

	printf("ctime() formats the time() value as: %s", ctime(&currentTime));

	printf("mktime() of gmtime() value: %ld secs\n", (long)mktime(&utcTimeStruct));

	printf("mktime() of localtime() value: %ld secs\n", (long)mktime(&localTimeStruct));

	exit(EXIT_SUCCESS);
}

