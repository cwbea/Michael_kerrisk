#include <signal.h>
#include <unistd.h>
#include <string.h>

typedef void (*sighandler_t)(int);

sighandler_t signal(int sig, sighandler_t handler)
{
	struct sigaction new_action;
	struct sigaction old_action;

	new_action.sa_handler = handler;

	sigemptyset(&new_action.sa_mask);

	new_action.sa_flags = SA_RESTART;

	if (sigaction(sig, &new_action, &old_action) == -1)
		return SIG_ERR;
	else
		return old_action.sa_handler;
}

void my_handler(int sig)
{
	(void) sig;

	const char msg[] = "Caught SIGINT (Ctrl+C)\n";
	write(STDOUT_FILENO, msg, strlen(msg));
}

int main(void)
{
	signal(SIGINT, my_handler);

	const char start_msg[] = "Programming. Press Ctrl+C to trigger SIGINT.\n";
	write(STDOUT_FILENO, start_msg, strlen(start_msg));

	while (1)
	{
		sleep(1);
	}

	return 0;
}
