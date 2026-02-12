#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>

#define BUF_SIZE 1

void usage(const char *progname)
{
	fprintf(stderr, "Usage: %s sleep-time...\n", progname);
	exit(EXIT_FAILURE);
}

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void fatal(const char *msg)
{
	fprintf(stderr, "%s\n", msg);
	exit(EXIT_FAILURE);
}

const char *currTime(const char *fmt)
{
	static char buf[64];
	time_t t = time(NULL);
	struct tm tm;
	localtime_r(&t, &tm);
	strftime(buf, sizeof(buf), fmt, &tm);
	return buf;
}

int getInt(const char *s)
{
	char *end;
	long val = strtol(s, &end, 10);
	if (end == s || *end != '\0' || val < 0)
	{
		fprintf(stderr, "Invalid number: %s\n", s);
		exit(EXIT_FAILURE);
	}

	return (int)val;
}

int main(int argc, char *argv[])
{
	int pfd[2];
	int j, dummy;

	if (argc < 2 || strcmp(argv[1], "--help") == 0)
		usage(argv[0]);

	setbuf(stdout, NULL);

	printf("%s Parent started\n", currTime("%T"));

	if (pipe(pfd) == -1)
		errExit("pipe");

	for (j = 1; j < argc; j++)
	{
		switch (fork())
		{
			case -1:
				errExit("fork");
				exit(EXIT_FAILURE);

			case 0:
				if (close(pfd[0]) == -1)
					errExit("close");

				sleep(getInt(argv[j]));

				printf("%s Child %d (PID=%ld) closing pipe\n",
						currTime("%T"), j, (long)getpid());

				if (close(pfd[1]) == -1)
					errExit("close");

				_exit(EXIT_SUCCESS);

			default:
				break;
		}
	}

	if (close(pfd[1]) == -1)
		errExit("close");

	if (read(pfd[0], &dummy, 1) != 0)
		fatal("parent didn't get EOF");

	printf("%s Parent ready to go\n", currTime("%T"));

	if (close(pfd[0]) == -1)
		errExit("close");

	exit(EXIT_SUCCESS);
}
