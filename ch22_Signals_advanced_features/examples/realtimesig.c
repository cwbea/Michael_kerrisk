#include <signal.h>
#include <stdio.h>
#include <sys/resource.h>

int main(void)
{
	printf("SIGRTMIN = %d\n", SIGRTMIN);
	printf("SIGRTMAX = %d\n", SIGRTMAX);
	printf("Number of realtime signals = %d\n", SIGRTMAX - SIGRTMIN + 1);


	struct rlimit rl;
	if (getrlimit(RLIMIT_SIGPENDING, &rl) == 0)
	{
		printf("Pending signals (soft limit): %ld\n", (long)rl.rlim_cur);
		printf("Pending signals (hard limit): %ld\n", (long)rl.rlim_max);
	}
	else
	{
		perror("getrlimit");
	}

	return 0;
}


