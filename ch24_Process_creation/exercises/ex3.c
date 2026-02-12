#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/resource.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>
#include <errno.h>

static void set_core_unlimited(void)
{
	struct rlimit rl;
	rl.rlim_cur = RLIM_INFINITY;
	rl.rlim_max = RLIM_INFINITY;
	if (setrlimit(RLIMIT_CORE, &rl) == -1)
	{
		perror("setrlimit(RLIMIT_CORE)");
	}
}

int dump_now(void)
{
	pid_t parent = getpid();
	pid_t child = fork();

	if (child < 0)
	{
		perror("fork");
		return -1;
	}

	if (child == 0)
	{
		char pid_str[32];
		snprintf(pid_str, sizeof(pid_str), "%d", (int)parent);

		if (kill(parent, SIGSTOP) == -1)
		{
			perror("helper: kill(SIGSTOP)");
		}

		execlp("gcore", "gcore", pid_str, (char *)NULL);

		{
			char *const args[] = {
				"gdb", "--batch", "-p", pid_str,
				"-ex", "gcore",
				"-ex", "detach",
				"-ex", "quit",
				NULL
			};
			
			execvp("gdb", args);
		}

		fprintf(stderr, "helper: failed to exec gcore/gdb: %s\n", strerror(errno));

		if (kill(parent, SIGCONT) == -1)
		{
			perror("helper: kill(SIGCONT) after failure");
		}

		_exit(127);
	}

	else
	{
		int status;
		if (waitpid(child, &status, 0) == -1)
		{
			perror("waitpid");
			return -1;
		}

		if (WIFEXITED(status))
		{
			int code = WEXITSTATUS(status);
			if (code == 0)
			{
				return 0;
			}
			else
			{
				fprintf(stderr, "helper exited with code %d\n", code);
				return -1;
			}
		}

		else if (WIFSIGNALED(status))
		{
			fprintf(stderr, "helper kileld by signal %d\n", WTERMSIG(status));
			return -1;
		}
		else
		{
			fprintf(stderr, "helper ended abnormally\n");
			return -1;
		}
	}
}


int main(void)
{
	set_core_unlimited();

	printf("PID %d. Doing some work...\n", (int)getpid());
	fflush(stdout);

	if (dump_now() == 0)
	{
		printf("Core dump created successfully! Continuing execution...\n");
	}
	else
	{
		fprintf(stderr, "Core dump failed.\n");
	}


	printf("Doing more work. Exiting normally.\n");
	return 0;
}

		

