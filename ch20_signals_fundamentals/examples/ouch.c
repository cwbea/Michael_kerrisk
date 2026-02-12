#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void sigHandler(int signalNumber)
{
	(void) signalNumber;
	printf("Ouch! You pressed Ctrl + C\n");
}

int main(void)
{
	int counter;

	if (signal(SIGINT, sigHandler) == SIG_ERR)
	{
		perror("signal");
		return 1;
	}

	for (counter = 0; ; counter++)
	{
		printf("%d\n", counter);
		sleep(3);
	}

	return 0;
}
