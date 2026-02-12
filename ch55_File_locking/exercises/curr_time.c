#include "curr_time.h"
#include <time.h>
#include <stdio.h>

#define BUF_SIZE 1024

char *currTime(const char *format)
{
	static char buf[BUF_SIZE];	//static buffer
	time_t t;
	struct tm *tm_info;

	//get current time (secs)
	t = time(NULL);
	if (t == -1)
	{
		return NULL;
	}

	//convert to broken down local time
	tm_info = localtime(&t);
	if (tm_info == NULL)
	{
		return NULL;
	}

	//format time into buffer using strftime()
	if (strftime(buf, BUF_SIZE, format, tm_info) == 0)
	{
		return NULL;
	}

	return buf;
}

