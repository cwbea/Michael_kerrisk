#define _GNU_SOURCE

#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

static int int_to_str(int num, char *buf, int size)
{
	int i = size - 1;
	buf[i] = '\0';
	if (num == 0)
	{
		buf[--i] = '0';
	}
	else
	{
		while (num > 0 && i > 0)
		{
			buf[--i] = '0' + (num % 10);
			num /= 10;
		}
	}

	return size - 1 -i;
}

static void handler(int sig, siginfo_t *info, void *ucontext)
{
	char buf[128];
	int len = 0;

	const char *msg1 = "Handler: caught signal ";
	while (msg1[len] != '\0')
	{
		buf[len] =  msg1[len];
		len++;
	}

	len += int_to_str(sig, buf + len, sizeof(buf) - len - 1);
	buf[len++] = '\n';

	write(STDOUT_FILENO, buf, len);

	(void)ucontext;
	(void)info;
}

int main(void)
{
	struct sigaction sa;

	sa.sa_sigaction = handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_SIGINFO;

	if (sigaction(SIGUSR1, &sa, NULL) == -1)
	{
		const char *err = "sigaction failed\n";

		write(STDERR_FILENO, err, sizeof("sigaction failed\n") - 1);
		exit(EXIT_FAILURE);
	}

	const char *msg = "Receiver ready. Send SIGUSR1 to this PID.\n";
	write(STDOUT_FILENO, msg, sizeof("Receiver ready."
				"Send SIGUSR1 to this PID.\n") - 1);

	while(1)
	{
		pause();
	}
}
