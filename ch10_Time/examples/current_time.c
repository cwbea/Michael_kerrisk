#include <stdio.h>
#include "curr_time.h"

int main(void)
{
	char *customFormatTime = currTime("%Y-%m-%d %H:%M:%S");
	if (customFormatTime != NULL)
	{
		printf("Custom formatted time: %s\n", customFormatTime);
	}
	else
	{
		printf("Error: could not get formatted time\n");
	}

	char *defaultFormatTime = currTime(NULL);
	if (defaultFormatTime != NULL)
	{
		printf("Default formatted time: %s\n", defaultFormatTime);
	}
	else
	{
		printf("Error: could not get default formatted time\n");
	}

	return 0;
}
