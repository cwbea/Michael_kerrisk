#define _POSIX_C_SOURCE 199309

#include <string.h>
#include <stdlib.h>
#include <time.h>

void itimerspecFromStr(char *inputString, struct itimerspec *timeSpec)
{
	char *cptr;
	char *sptr;

	cptr = strchr(inputString, ':');
	if (cptr != NULL)
	{
		*cptr = '\0';
	}

	sptr = strchr(inputString, '/');
	if (sptr != NULL)
	{
		*sptr = '\0';
	}

	timeSpec->it_value.tv_sec = atoi(inputString);
	timeSpec->it_value.tv_nsec = (sptr != NULL) ? atoi(sptr + 1) : 0;

	if (cptr == NULL)
	{
		timeSpec->it_interval.tv_sec = 0;
		timeSpec->it_interval.tv_nsec = 0;
	}
	else
	{
		sptr = strchr(cptr + 1, '/');
		if (sptr != NULL)
			*sptr = '\0';

		timeSpec->it_interval.tv_sec = atoi(cptr + 1);
		timeSpec->it_interval.tv_nsec = (sptr != NULL) ? atoi(sptr + 1) : 0;
	}
}
