#include <sys/types.h>
#include <sys/msg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <stdarg.h>
#include <ctype.h>

void usageErr(const char *fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);
	fprintf(stderr, "Usage: ");
	vfprintf(stderr, fmt, ap);
	va_end(ap);
	exit(EXIT_FAILURE);
}

void errExit(const char *fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);
	fprintf(stderr, "Usage: ");
	vfprintf(stderr, fmt, ap);
	va_end(ap);

	if (errno != 0)
		fprintf(stderr, ": %s\n", strerror(errno));
	else
		fprintf(stderr, "\n");
	
	exit(EXIT_FAILURE);
}

int getInt(const char *arg, int flags, const char *name)
{
	char *endptr;
	long val;

	(void) flags;

	errno = 0;
	val = strtol(arg, &endptr, 10);

	if (errno == ERANGE || val > INT_MAX || val < INT_MIN)
	{
		fprintf(stderr, "%s out of range: %s\n", name, arg);
		exit(EXIT_FAILURE);
	}

	if (endptr == arg || *endptr != '\0')
	{
		fprintf(stderr, "Invalid %s: %s\n", name, arg);
		exit(EXIT_FAILURE);
	}

	return (int) val;
}


int main(int argc, char *argv[])
{
	struct msqid_ds ds;
	int msqid;

	if (argc != 3 || strcmp(argv[1], "--help") == 0)
		usageErr("%s msqid max-bytes\n", argv[0]);

	//retrieve message queue ID
	msqid = getInt(argv[1], 0, "msqid");

	//fetch current settings of the kernel
	if (msgctl(msqid, IPC_STAT, &ds) == -1)
		errExit("msgctl IPC_STAT");

	//modify the maximum number of bytes allowed in the kernel
	ds.msg_qbytes = getInt(argv[2], 0, "max-bytes");

	//write the updated settings back to the kernel
	if (msgctl(msqid, IPC_SET, &ds) == -1)
		errExit("msgctl IPC_SET");

	printf("Updated queue %d: max-bytes set to %ld\n", msqid, 
			(long) ds.msg_qbytes);

	exit(EXIT_SUCCESS);
}


