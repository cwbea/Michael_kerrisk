#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>

int main(int argc, char *argv[])
{
	pid_t childPid;

	if (argc > 1 && strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s [exit-status]\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	switch (fork())
	{
		case -1:
			perror("fork");
			exit(EXIT_FAILURE);

		case 0:
			printf("Child started with PID = %ld\n", (long)getpid());

			if (argc > 1)
			{
				exit(atoi(argv[1]));
			}
			else
			{
				for (;;)
					pause();
			}

			exit(EXIT_FAILURE);

		default:
			for (;;)
			{
				siginfo_t info;
				int ret;

				ret = waitid(P_ALL, 0, &info, 
						WEXITED | WSTOPPED
#ifdef WCONTINUED
						|WCONTINUED
#endif
					    );

				if (ret == -1)
				{
					perror("waitid");
					exit(EXIT_FAILURE);
				}

				printf("waitid() returned:\n");
				printf("  Child PID: %ld\n", (long)info.si_pid);
				printf("  si_code:   %d ", info.si_code);

				switch (info.si_code)
				{
					case CLD_EXITED:	
						printf("(Child exited)\n"); 
						break;
					
					case CLD_KILLED:	
						printf("(child killed)\n"); 
						break;
					
					case CLD_DUMPED:	
						printf("(Child dumped core)\n");
						break;

					case CLD_STOPPED:
						printf("Child stopped)\n");
						break;

					case CLD_TRAPPED:
						printf("(traced child trapped)\n");
						break;

					case CLD_CONTINUED:
						printf("(child continued)\n");
						break;

					default:
						printf("(other)\n");
						break;
				}

				printf("  si_status: %d\n", info.si_status);

				if (info.si_code == CLD_EXITED || info.si_code == CLD_KILLED ||
						info.si_code == CLD_DUMPED)
				{
					exit(EXIT_SUCCESS);
				}
			}
	}
}


			


