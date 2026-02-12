#define _POSIX_C_SOURCE 199309L

#include <signal.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>

int main(int argc, char *argv[])
{
	int signal_number;
	int number_of_signals;
	int counter;
	int signal_data;
	union sigval signal_value;

	if (argc < 4 || strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s pid signal-number data [num-signals]\n",
				argv[0]);

		exit(EXIT_FAILURE);
	}

	printf("%s: MY PID is %ld, My UID is %ld\n",
			argv[0], (long)getpid(), (long)getuid());


	pid_t target_pid = (pid_t)strtol(argv[1], NULL, 10);
	signal_number = atoi(argv[2]);
	signal_data = atoi(argv[3]);
	number_of_signals = (argc > 4) ? atoi(argv[4]) : 1;

	for (counter = 0; counter < number_of_signals; counter++)
	{
		signal_value.sival_int = signal_data + counter;

		if (sigqueue(target_pid, signal_number, signal_value) == -1)
		{
			perror("sigqueue failed");
			exit(EXIT_FAILURE);
		}
	}

	exit(EXIT_SUCCESS);
}


