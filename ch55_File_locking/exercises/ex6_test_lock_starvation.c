#include <sys/stat.h>
#include <fcntl.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/wait.h>
#include <time.h>

#define TEST_FILE "lockfile.dat"
#define NUM_READERS 5
#define NUM_WRITERS 3
#define LOCK_DURATION 2

void print_with_time(const char *msg, pid_t pid, const char *lock_type)
{
	time_t now = time(NULL);
	struct tm *t = localtime(&now);
	printf("[%02d:%02d:%02d] PID %ld (%s): %s\n", t->tm_hour, t->tm_min, t->tm_sec,
		(long)pid, lock_type, msg);

	fflush(stdout);
}

int acquire_lock(int fd, int lock_type, const char *type_name)
{
	struct flock fl;
	fl.l_type = lock_type;
	fl.l_whence = SEEK_SET;
	fl.l_start = 0;
	fl.l_len = 0;	//lock entire file

	print_with_time("Requesting lock...", getpid(), type_name);

	if (fcntl(fd, F_SETLKW, &fl) == -1)
	{
		perror("fcntl F_SETLKW");
		return -1;
	}

	print_with_time("*** ACQUIRED LOCK ***", getpid(), type_name);
	return 0;
}

int release_lock(int fd, const char *type_name)
{
	struct flock fl;
	fl.l_type = F_UNLCK;
	fl.l_whence = SEEK_SET;
	fl.l_start = 0;
	fl.l_len = 0;

	if (fcntl(fd, F_SETLK, &fl) == -1)
	{
		perror("fcntl F_SETLK unlock");
		return -1;
	}

	print_with_time("Released lock", getpid(), type_name);
	return 0;
}

void reader_process(int reader_num, int start_delay)
{
	sleep(start_delay);

	int fd = open(TEST_FILE, O_RDONLY);
	if (fd == -1)
	{
		perror("open");
		exit(EXIT_FAILURE);
	}

	char type_name[20];
	snprintf(type_name, sizeof(type_name), "READER-%d", reader_num);

	if (acquire_lock(fd, F_RDLCK, type_name) == 0)
	{
		sleep(LOCK_DURATION);
		release_lock(fd, type_name);
	}

	close(fd);
	exit(EXIT_SUCCESS);
}

void writer_process(int writer_num, int start_delay)
{
	sleep(start_delay);

	int fd = open(TEST_FILE, O_WRONLY);
	if (fd == -1)
	{
		perror("open");
		exit(EXIT_FAILURE);
	}

	char type_name[20];
	snprintf(type_name, sizeof(type_name), "WRITER-%d", writer_num);

	if (acquire_lock(fd, F_WRLCK, type_name) == 0)
	{
		sleep(LOCK_DURATION);
		release_lock(fd, type_name);
	}

	close(fd);
	exit(EXIT_SUCCESS);
}

void test_write_starvation()
{
	printf("\n");
	printf("=============================================\n");
	printf("TEST 1: Write Lock starvation by Read Locks\n");
	printf("=============================================\n");
	printf("Expected: Reader processes may starve the writer\n");
	printf("Pattern: R1 holds lock, W1 waits, R2,R3,R4 request locks\n\n");

	pid_t pid;

	if ((pid = fork()) == 0)
	{
		reader_process(1, 0);
	}

	sleep(1);

	if ((pid = fork()) == 0)
	{
		writer_process(1, 0);
	}

	sleep(1);

	for (int i = 2; i <= 4; i++)
	{
		if ((pid = fork()) == 0)
		{
			reader_process(i, 0);
		}

		usleep(1000000);
	}

	for (int i = 0; i < 4; i++)
	{
		wait(NULL);
	}

	printf("\n Test 1 complete. Observe if writer was starved readers.\n");
}


void test_no_priority()
{
	printf("\n");
	printf("================================================\n");
	printf("TEST 2: No priority Between Readers and Writers\n");
	printf("Expected: Lock grant order is indeterminate (scheduling-dependent\n");
	printf("Pattern: One holder, multiple waiters of both types\n\n");

	pid_t pid;

	if ((pid = fork()) == 0)
	{
		writer_process(1, 0);
	}

	sleep(1);

	if ((pid = fork()) == 0) reader_process(1, 0);
	usleep(1000000);

	if ((pid = fork()) == 0) writer_process(2, 0);
	usleep(1000000);

	if ((pid = fork()) == 0) reader_process(2, 0);
	usleep(1000000);

	if ((pid = fork()) == 0) writer_process(3, 0);
	usleep(1000000);

	if ((pid = fork()) == 0) reader_process(3, 0);
	usleep(1000000);

	for (int i = 0; i < 6; i++)
	{
		wait(NULL);
	}

	printf("\nTest 2 complete. Observe the order locks were granted.\n");
}

void test_non_fifo()
{
	printf("\n");
	printf("=================================================\n");
	printf("TEST 3: Non-FIFO Lock Granting (Run Multiple Times)\n");
	printf("Expected: Order may vary between runs due to scheduling\n\n");

	for (int run = 1; run <= 3; run++)
	{
		printf("\n--- Run %d ----\n", run);

		pid_t pid;

		if ((pid = fork()) == 0)
		{
			writer_process(0, 0);
		}

		sleep(1);

		for (int i = 1; i <= 4; i++)
		{
			if ((pid = fork()) == 0)
			{
				writer_process(i, 0);
			}
			usleep(500000);
		}

		for (int i = 0; i < 5; i++)
		{
			wait(NULL);
		}

		sleep(1);
	}

	printf("\nTest 3 complete. Compare the order across runs.\n");
}


int main(int argc, char *argv[])
{
	int fd = open(TEST_FILE, O_CREAT | O_RDWR, 0666);
	if (fd == -1)
	{
		perror("open");
		exit(EXIT_FAILURE);
	}

	write(fd, "test data\n", 10);
	close(fd);

	printf("File Locking Starvation and Priority Tests\n");
	printf("===========================================\n");
	printf("Test file: %s\n", TEST_FILE);
	printf("Lock duration: %d seconds\n", LOCK_DURATION);

	if (argc > 1)
	{
		int test_num = atoi(argv[1]);
		switch (test_num)
		{
			case 1: test_write_starvation(); break;
			case 2: test_no_priority(); break;
			case 3: test_non_fifo(); break;
			default:
				printf("Usage: %s [test_number]\n", argv[0]);
				printf("  1 - Write lock starvation test\n");
				printf("  2 - No priority test\n");
				printf("  3 - Non-FIFO test\n");
				exit(EXIT_FAILURE);
		}
	}
	else
	{
		test_write_starvation();
		sleep(2);
		test_no_priority();
		sleep(2);
		test_non_fifo();
	}

	printf("\n==========================================\n");
	printf("All tests complete!\n");
	printf("============================================\n");

	unlink(TEST_FILE);

	exit(EXIT_SUCCESS);
}

