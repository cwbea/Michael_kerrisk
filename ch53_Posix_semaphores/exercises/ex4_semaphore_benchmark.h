#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <errno.h>

//calculate time difference in milliseconds
double get_time_diff_ms(struct timespec *start, struct timespec *end)
{
	return (end->tv_sec - start->tv_sec) * 1000.0 +
	       (end->tv_nsec - start->tv_nsec) / 1000000.0;
}

//print usage info
void print_usage(const char *prog_name)
{
	fprintf(stderr, "Usage: %s <num_iterations>\n", prog_name);
	fprintf(stderr, "Example: %s 1000000\n", prog_name);
	exit(EXIT_FAILURE);
}
