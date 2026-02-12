#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
	int local_stack_var = 222;

	switch (vfork())
	{
		case -1:
			perror("vfork error");
			exit(EXIT_FAILURE);

		case 0:
			sleep(3);
			write(STDOUT_FILENO, "Child executing\n", 16);
			local_stack_var *= 3;
			_exit(EXIT_SUCCESS);

		default:
			write(STDOUT_FILENO, "Parent executing\n", 17);
			printf("local_stack_var=%d\n", local_stack_var);
			exit(EXIT_SUCCESS);
	}
}

