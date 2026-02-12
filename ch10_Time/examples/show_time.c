#include <time.h>
#include <locale.h>
#include "hdr.h"

#define BUF_SIZE 200

int main(void)
{
	time_t currentTime;
	struct tm *localTime;
	char buffer[BUF_SIZE];

	if (setlocale(LC_ALL, "") == NULL)
		errExit("setlocale");

	currentTime = time(NULL);

	printf("ctime() of time() value is:\n%s", ctime(&currentTime));

	localTime = localtime(&currentTime);

	if (localTime == NULL)
		errExit("localtime");

	printf("asctime() of local time is:\n%s", asctime(localTime));

	if (strftime(buffer, BUF_SIZE, "%A, %d %B %Y, %H:%M:%S %Z", localTime) == 0)
		fatal("strftime returned 0");

	printf("strftime() of local time is: %s\n", buffer);

	exit(EXIT_SUCCESS);
}
