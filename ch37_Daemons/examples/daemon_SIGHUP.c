#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <signal.h>
#include <time.h>
#include <stdarg.h>
#include <errno.h>
#include "become_daemon.h"

static const char *LOG_FILE = "/tmp/ds.log";
static const char *CONFIG_FILE = "/tmp/ds.conf";

static FILE *logfp = NULL;

static void logMessage(const char *format, ...)
{
	va_list argList;
	const char *TIMESTAMP_FMT = "%F %X";
#define TS_BUF_SIZE sizeof("YYYY-MM-DD HH:MM:SS")
	char timestamp[TS_BUF_SIZE];
	time_t t;
	struct tm *loc;

	//get current time
	t = time(NULL);
	loc = localtime(&t);

	//print timestamp to logfile, or unknown if error
	if (loc == NULL || 
		strftime(timestamp, TS_BUF_SIZE, TIMESTAMP_FMT, loc) == 0)
		fprintf(logfp, "???Unknown time???: ");
	else
		fprintf(logfp, "%s: ", timestamp);

	//print the actual message (like printf, but into log file)
	va_start(argList, format);
	vfprintf(logfp, format, argList);
	fprintf(logfp, "\n");
	va_end(argList);
}

static void logOpen(const char *logFilename)
{
	mode_t m;

	m = umask(077);
	logfp = fopen(logFilename, "a");
	umask(m);

	if (logfp == NULL)
		exit(EXIT_FAILURE);

	setbuf(logfp, NULL);

	logMessage("Opened log file");
}

static void logClose(void)
{
	logMessage("Closing log file");
	fclose(logfp);
}


static void readConfigFile(const char *configFilename)
{
	FILE *configfp;
#define SBUF_SIZE 100
	char str[SBUF_SIZE];

	configfp = fopen(configFilename, "r");
	if (configfp != NULL)
	{
		if (fgets(str, SBUF_SIZE, configfp) == NULL)
			str[0] = '\0';
		else
			str[strcspn(str, "\n")] = '\0';

		logMessage("Read config file: %s", str);
		fclose(configfp);
	}
}


static volatile sig_atomic_t hupReceived = 0;

static void sighupHandler(int sig)
{
	(void) sig;

	hupReceived = 1;
}


int main(void)
{
	struct sigaction sa;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = sighupHandler;

	if (sigaction(SIGHUP, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

	if (becomeDaemon(0) == -1)
	{
		perror("becomeDaemon");
		exit(EXIT_FAILURE);
	}

	logOpen(LOG_FILE);
	readConfigFile(CONFIG_FILE);

	const int SLEEP_TIME = 15;
	int count = 0;
	int unslept = SLEEP_TIME;

	for (;;)
	{
		unslept = sleep(unslept);

		if (hupReceived)
		{
			hupReceived = 0;
			logClose();
			logOpen(LOG_FILE);
			readConfigFile(CONFIG_FILE);
		}

		if (unslept == 0)
		{
			count++;
			logMessage("Main: %d", count);
			unslept = SLEEP_TIME;
		}
	}

	exit(EXIT_SUCCESS);
}


