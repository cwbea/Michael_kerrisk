#include <stdio.h>
#include <time.h>
#include <stdlib.h>

int main(void)
{
	time_t rawtime;
	struct tm *timeinfo;

	time(&rawtime);
	timeinfo = gmtime(&rawtime);

	printf("Year: %d\n", timeinfo->tm_year + 1900);
	printf("Month: %d\n", timeinfo->tm_mon + 1);
	printf("Day: %d\n", timeinfo->tm_mday);

	exit(EXIT_SUCCESS);
}
