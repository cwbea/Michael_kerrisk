#include <stdio.h>
#include <time.h>
#include <stdlib.h>

int main(void)
{
	
	struct tm *rawtime = malloc(sizeof(struct tm));
	
	if (rawtime == NULL)
	{
		perror("malloc failed\n");
		return 1;
	}

	rawtime->tm_sec = 50;
	rawtime->tm_min = 20;
	rawtime->tm_hour = 21;
	rawtime->tm_mday = 31;
	rawtime->tm_mon = 7;
	rawtime->tm_year = 2025 - 1900;

	time_t seconds = mktime(rawtime);

	printf("Seconds since Epoch: %ld\n", (long)seconds);
	printf("Normalised date and time: %s", asctime(rawtime));

	free(rawtime);

	return 0;
}





	

