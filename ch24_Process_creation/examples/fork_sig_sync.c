#include <stdio.h>      
#include <stdlib.h>     
#include <unistd.h>     
#include <signal.h>     
#include <errno.h>      
#include <string.h>     


#define SYNC_SIGNAL SIGUSR1


const char* currTime(const char* format) {
	(void) format;
    return "HH:MM:SS"; // Dummy implementation
}

int main(void)
{
    pid_t childPid;

    sigset_t blockMask, waitMask;

    siginfo_t siginfo;

    setbuf(stdout, NULL);

    sigemptyset(&blockMask);

    sigaddset(&blockMask, SYNC_SIGNAL);

    if (sigprocmask(SIG_BLOCK, &blockMask, NULL) == -1) {
        perror("sigprocmask error");
        exit(EXIT_FAILURE);
    }


    childPid = fork();

    switch (childPid) {
        case -1:
  
            perror("fork error");
            exit(EXIT_FAILURE);

        case 0:
            
	    printf("[%s %ld] Child started - doing some work\n",
                   currTime("%T"), (long) getpid());

            
            sleep(2);

            
            printf("[%s %ld] Child about to signal parent\n",
                   currTime("%T"), (long) getpid());

           
            if (kill(getppid(), SYNC_SIGNAL) == -1) {
                perror("kill error");
                _exit(EXIT_FAILURE);
            }

            
            _exit(EXIT_SUCCESS);

        default:
            
	    printf("[%s %ld] Parent waiting for child signal\n",
                   currTime("%T"), (long) getpid());

            
            sigemptyset(&waitMask);

           
            sigaddset(&waitMask, SYNC_SIGNAL);

           
            if (sigwaitinfo(&waitMask, &siginfo) == -1) {
                perror("sigwaitinfo error");
                exit(EXIT_FAILURE);
            }

           
            printf("[%s %ld] Parent got signal %d from child\n",
                   currTime("%T"), (long) getpid(), siginfo.si_signo);

           
            exit(EXIT_SUCCESS);
    }
}

