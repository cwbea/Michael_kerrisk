#include <stdio.h>
#include <syslog.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
	if (argc < 2)
	{
		printf("Usage: %s <message>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	int priority = LOG_INFO;

	if (argc >= 3)
	{
		if (strcmp(argv[2], "err") == 0)
		{
			priority = LOG_ERR;
		}

		else if (strcmp(argv[2], "debug") == 0)
		{
			priority = LOG_DEBUG;
		}

		else if (strcmp(argv[2], "info") == 0)
		{
			priority = LOG_INFO;
		}

		else if (strcmp(argv[2], "warning") == 0)
		{
			priority = LOG_WARNING;
		}
		
		else
		{
			printf("Unknown level '%s' using INFO by default.\n",
					argv[2]);

			priority = LOG_INFO;
		}

	}



	openlog("mylogger", LOG_PID, LOG_USER);

	syslog(priority, "%s", argv[1]);

	closelog();
	return EXIT_SUCCESS;
}


