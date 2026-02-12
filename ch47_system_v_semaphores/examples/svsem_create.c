#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/stat.h>
#include <unistd.h>

void usageError(const char *progName, const char *msg)
{
	if (msg != NULL)
		fprintf(stderr, "%s", msg);

	fprintf(stderr, "Usage: %s "
		"[-cx] {-f pathname | -k key | -p} num-sems [octal-perms]\n", progName);

	fprintf(stderr, "  -c		use IPC_CREAT flag\n");
	fprintf(stderr, "  -x		use IPC_EXCL flag\n");
	fprintf(stderr, "  -f pathname  Generate key using ftok()\n");
	fprintf(stderr, "  -k key	Use 'key' as key\n");
	fprintf(stderr, "  -p		Use IPC_PRIVATE key\n");
	exit(EXIT_FAILURE);
}

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void cmdLineErr(const char *msg)
{
	fprintf(stderr, "%s", msg);
	exit(EXIT_FAILURE);
}

int getInt(const char *str, int base, const char *argName)
{
	char *endptr;
	long value;

	value = strtol(str, &endptr, base);
	if (*endptr != '\0')
	{
		fprintf(stderr, "Invalid integer for %s: %s\n", argName, str);
		exit(EXIT_FAILURE);
	}

	return (int)value;
}

int main(int argc, char *argv[])
{
	int numKeyFlags = 0; //count how many of -f, -k or -p were used
	int flags = 0;        //store IPC_CREAT or IPC_EXCL bits
	long lkey;	     //used to store key value from -k
	key_t key;          //key to identify semaphore
	int opt;           //used by getopt() to read options
	
	//loop through all cmd-line options usign getopt
	while ((opt = getopt(argc, argv, "cf:k:px")) != -1)
	{
		switch (opt)
		{
			case 'c':
				flags |= IPC_CREAT;
				break;

			case 'x':
				flags |= IPC_EXCL;
				break;

			case 'f':
				key = ftok(optarg, 1);
				if (key == -1)
					errExit("ftok");
				numKeyFlags++;
				break;

			case 'k':
				if (sscanf(optarg, "%li", &lkey) != 1)
					cmdLineErr(""
					"-k option requires a numeric argument\n");
				key = lkey;
				numKeyFlags++;
				break;

			case 'p':
				key = IPC_PRIVATE;
				numKeyFlags++;
				break;

			default:
				usageError(argv[0], NULL);
		}
	}
	
	//verify correct usage of options
	if (numKeyFlags != 1)
		usageError(argv[0], "Exactly one of the options "
			           " -f, -k or -p must be  supplied\n.");

	if (optind >= argc)
		usageError(argv[0], "Must specify number of semaphores\n");

	//convert number of semaphores argument to integer
	int numSems = getInt(argv[optind], 0, "num-sems");

	//determine permissions: if not given, use default 0600
	unsigned int perms = (argc <= optind + 1) ?
			     (S_IRUSR | S_IWUSR) :
			     getInt(argv[optind + 1], 8, "octal-perms");

	//create or get the semaphore set
	int semid = semget(key, numSems, flags | perms);
	if (semid == -1)
		errExit("semget");

	//print the semaphore ID on success
	printf("%d\n", semid);
	exit(EXIT_SUCCESS);
}

	

