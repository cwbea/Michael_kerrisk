#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/wait.h>
#include <string.h>

#define LOCK_FILE "fcntl_deadlock_test.dat"
#define REGION_A_START 0
#define REGION_A_SIZE 100
#define REGION_B_START 100
#define REGION_B_SIZE 100

int lock_region(int fd, off_t start, off_t length, const char *process_name)
{
    struct flock fl;

    fl.l_type = F_WRLCK;
    fl.l_whence = SEEK_SET;
    fl.l_start = start;
    fl.l_len = length;

    printf("[%s PID=%ld] Attempting to lock bytes %lld-%lld\n", 
        process_name, (long)getpid(), (long long)start, 
        (long long)(start + length - 1));

    if (fcntl(fd, F_SETLKW, &fl) == -1)
    {
        if (errno == EDEADLK)
        {
            printf("[%s PID=%ld] *** DEADLOCK DETECTED (EDEADLK) ***\n",
                process_name, (long)getpid());
            return -2;
        }
        perror("fcntl lock");
        return -1;
    }

    printf("[%s PID=%ld] ✓ Successfully locked bytes %lld-%lld\n",
        process_name, (long)getpid(), (long long)start, 
        (long long)(start + length - 1));

    return 0;
}

void child_process(int fd)
{
    const char *proc_name = "CHILD";

    printf("\n[%s PID=%ld] Child process started\n", proc_name, (long)getpid());
    sleep(1);

    /* Child locks region B (100-199) */
    if (lock_region(fd, REGION_B_START, REGION_B_SIZE, proc_name) == -1)
    {
        exit(EXIT_FAILURE);
    }

    printf("[%s PID=%ld] Holding lock on region B (100-199)\n", 
        proc_name, (long)getpid());
    
    sleep(2);
    
    /* Now try to LOCK region A - KERNEL WILL DETECT DEADLOCK!  */
    printf("[%s PID=%ld] Now trying to lock region A (locked by parent)...\n",
        proc_name, (long)getpid());
    
    int result = lock_region(fd, REGION_A_START, REGION_A_SIZE, proc_name);
    
    if (result == -2)
    {
        printf("[%s PID=%ld]  Deadlock correctly detected and prevented!\n",
            proc_name, (long)getpid());
    }
    
    printf("[%s PID=%ld] Child exiting\n", proc_name, (long)getpid());
    exit(EXIT_SUCCESS);
}

void parent_process(int fd, pid_t child_pid)
{
    const char *proc_name = "PARENT";

    printf("\n[%s PID=%ld] Parent process started\n", proc_name, (long)getpid());

    /* Parent locks region A (0-99) */
    if (lock_region(fd, REGION_A_START, REGION_A_SIZE, proc_name) == -1)
    {
        exit(EXIT_FAILURE);	
    }

    printf("[%s PID=%ld] Holding lock on region A (0-99)\n", 
        proc_name, (long)getpid());
    
    sleep(3);

    /* Now try to LOCK region B - may block or get EDEADLK */
    printf("[%s PID=%ld] Now trying to lock region B (locked by child)...\n", 
        proc_name, (long)getpid());

    int result = lock_region(fd, REGION_B_START, REGION_B_SIZE, proc_name); 

    if (result == -2)
    {
        printf("[%s PID=%ld]  Deadlock correctly detected and prevented!\n",
            proc_name, (long)getpid());
    }

    printf("[%s PID=%ld] Parent waiting for child to exit\n", 
        proc_name, (long)getpid());

    waitpid(child_pid, NULL, 0);

    printf("[%s PID=%ld] Parent exiting\n", proc_name, (long)getpid());
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    int fd;
    char init_data[200];
    pid_t child_pid;

    memset(init_data, 'X', 200);

    /* Create regular file (no mandatory locking needed) */
    fd = open(LOCK_FILE, O_RDWR | O_CREAT | O_TRUNC, 0600); 
    if (fd == -1)
    {
        perror("open");
        exit(EXIT_FAILURE);
    }

    if (write(fd, init_data, 200) != 200)
    {
        perror("initial write");
        exit(EXIT_FAILURE);
    }

    printf("=============================================\n");
    printf("fcntl() Lock-on-Lock Deadlock Demonstration\n");
    printf("=============================================\n");
    printf("[Main] Created file: %s\n", LOCK_FILE);
    printf("[Main] Region A: bytes 0-99\n");
    printf("[Main] Region B: bytes 100-199\n");
    printf("[Main] Kernel WILL detect deadlock via EDEADLK\n");

    close(fd);

    child_pid = fork();

    if (child_pid == -1)
    {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    /* Reopen in both processes */
    fd = open(LOCK_FILE, O_RDWR);
    if (fd == -1)
    {
        perror("open after fork");
        exit(EXIT_FAILURE);
    }

    if (child_pid == 0)
    {
        child_process(fd);
    }
    else
    {
        parent_process(fd, child_pid);
    }

    close(fd);

    if (child_pid != 0)
    {
        printf("\n=============================================\n");
        printf("Demonstration Complete!\n");
        printf("Kernel detected deadlock with EDEADLK\n");
        printf("=============================================\n");
        
        // unlink(LOCK_FILE);  // Keep file for inspection
    }

    exit(EXIT_SUCCESS);
}
