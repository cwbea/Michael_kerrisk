#define _GNU_SOURCE


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>

int main(int argc, char *argv[])
{
	int receivedSignal;
	siginfo_t signalInfo;
	sigset_t signalSet;

	if (argc < 1 && strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s [delay-secs]\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	printf("%s: PID is %ld\n", argv[0], (long)getpid());

	sigfillset(&signalSet);

	if (sigprocmask(SIG_SETMASK, &signalSet, NULL) == -1)
	{
		perror("sigprocmask");
		exit(EXIT_FAILURE);
	}
	
	printf("%s: all signals are now blocked\n", argv[0]);



	if (argc > 1)
	{
		printf("%s: about to delay %s seconds\n", argv[0], argv[1]);

		sleep(atoi(argv[1]));

		printf("%s: finished delay\n", argv[0]);
	}


	for (;;)
	{
		receivedSignal = sigwaitinfo(&signalSet, &signalInfo);

		if (receivedSignal == -1)
		{
			perror("sigwaitinfo");
			exit(EXIT_FAILURE);
		}

		if (receivedSignal == SIGINT || receivedSignal == SIGTERM)
		{
			exit(EXIT_SUCCESS);
		}

		printf("Got signal: %d (%s)\n", receivedSignal, strsignal(receivedSignal));

		printf("   si_signo=%d, si_code=%d (%s), si_value=%d\n",
				signalInfo.si_signo,
				signalInfo.si_code,
				(signalInfo.si_code == SI_USER) ? "SI_USER" :
				(signalInfo.si_code == SI_QUEUE) ? "SI_QUEUE" : "other",
				signalInfo.si_value.sival_int);

		printf("   si_pid=%ld, si_uid=%ld\n",
				(long)signalInfo.si_pid,
				(long)signalInfo.si_uid);
	}
}





