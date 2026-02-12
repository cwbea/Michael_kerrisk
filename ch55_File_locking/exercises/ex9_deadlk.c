#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/wait.h>
#include <string.h>

#define LOCK_FILE "mandatory_lock_test.dat"
#define REGION_A_START 0
#define REGION_A_SIZE 100
#define REGION_B_START 100
#define REGION_B_SIZE 100

/* Place a write lock on a byte range */
int lock_region(int fd, off_t start, off_t length, const char *process_name)
{
    struct flock fl;
    
    fl.l_type = F_WRLCK;      // Write lock (mandatory)
    fl.l_whence = SEEK_SET;
    fl.l_start = start;
    fl.l_len = length;
    
    printf("[%s PID=%ld] Locking bytes %lld-%lld\n",
           process_name, (long)getpid(), 
           (long long)start, (long long)(start + length - 1));
    
    if (fcntl(fd, F_SETLKW, &fl) == -1) 
    {
        perror("fcntl lock");
        return -1;
    }
    
    printf("[%s PID=%ld]  Locked bytes %lld-%lld\n",
           process_name, (long)getpid(),
           (long long)start, (long long)(start + length - 1));
    
    return 0;
}

/* Attempt to write to a byte range - will trigger deadlock detection */
int write_region(int fd, off_t start, const char *data, size_t length, 
                 const char *process_name)
{
    printf("[%s PID=%ld] Attempting to WRITE to bytes %lld-%lld\n",
           process_name, (long)getpid(),
           (long long)start, (long long)(start + length - 1));
    
    if (lseek(fd, start, SEEK_SET) == -1) 
    {
        perror("lseek");
        return -1;
    }
    
    ssize_t num_written = write(fd, data, length);
    
    if (num_written == -1) 
    {
        if (errno == EDEADLK) 
	{
            printf("[%s PID=%ld] *** WRITE FAILED - DEADLOCK DETECTED (EDEADLK) ***\n",
                   process_name, (long)getpid());
            return -2;  // Special return for deadlock
        }
        printf("[%s PID=%ld] Write failed: %s\n",
               process_name, (long)getpid(), strerror(errno));
        return -1;
    }
    
    printf("[%s PID=%ld]  Successfully wrote %zd bytes\n",
           process_name, (long)getpid(), num_written);
    
    return 0;
}

/* Child process:  locks region B, then tries to write to region A */
void child_process(int fd)
{
    const char *proc_name = "CHILD";
    char write_data[REGION_A_SIZE];
    
    memset(write_data, 'B', REGION_A_SIZE);  // Fill with 'B'
    
    printf("\n[%s PID=%ld] Child process started\n", 
           proc_name, (long)getpid());
    
    sleep(1);  // Let parent lock region A first
    
    /* Child locks region B (bytes 100-199) */
    if (lock_region(fd, REGION_B_START, REGION_B_SIZE, proc_name) == -1) 
    {
        exit(EXIT_FAILURE);
    }
    
    printf("[%s PID=%ld] Holding lock on region B (100-199)\n",
           proc_name, (long)getpid());
    
    sleep(2);  // Ensure parent is also ready
    
    /* Now try to WRITE to region A (bytes 0-99) - PARENT HAS IT LOCKED! */
    printf("[%s PID=%ld] Now trying to write to region A (locked by parent)...\n",
           proc_name, (long)getpid());
    
    int result = write_region(fd, REGION_A_START, write_data, REGION_A_SIZE, proc_name);
    
    if (result == -2) 
    {
        printf("[%s PID=%ld] Deadlock was detected and resolved by kernel!\n",
               proc_name, (long)getpid());
    }
    
    printf("[%s PID=%ld] Child exiting\n", proc_name, (long)getpid());
    exit(EXIT_SUCCESS);
}

/* Parent process: locks region A, then tries to write to region B */
void parent_process(int fd, pid_t child_pid)
{
    const char *proc_name = "PARENT";
    char write_data[REGION_B_SIZE];
    
    memset(write_data, 'A', REGION_B_SIZE);  // Fill with 'A'
    
    printf("\n[%s PID=%ld] Parent process started\n", 
           proc_name, (long)getpid());
    
    /* Parent locks region A (bytes 0-99) */
    if (lock_region(fd, REGION_A_START, REGION_A_SIZE, proc_name) == -1) 
    {
        exit(EXIT_FAILURE);
    }
    
    printf("[%s PID=%ld] Holding lock on region A (0-99)\n",
           proc_name, (long)getpid());
    
    sleep(3);  // Give child time to lock region B
    
    /* Now try to WRITE to region B (bytes 100-199) - CHILD HAS IT LOCKED! */
    printf("[%s PID=%ld] Now trying to write to region B (locked by child)...\n",
           proc_name, (long)getpid());
    
    int result = write_region(fd, REGION_B_START, write_data, REGION_B_SIZE, proc_name);
    
    if (result == -2) 
    {
        printf("[%s PID=%ld] Deadlock was detected and resolved by kernel!\n",
               proc_name, (long)getpid());
    }
    
    printf("[%s PID=%ld] Parent waiting for child to exit\n",
           proc_name, (long)getpid());
    
    waitpid(child_pid, NULL, 0);
    
    printf("[%s PID=%ld] Parent exiting\n", proc_name, (long)getpid());
}

int main(void)
{
    int fd;
    char init_data[200];
    pid_t child_pid;
    
    /* Initialize with 'X' characters */
    memset(init_data, 'X', 200);
    
    /* Create file with mandatory locking enabled */
    fd = open(LOCK_FILE, O_RDWR | O_CREAT | O_TRUNC, 
              S_ISGID | S_IRUSR | S_IWUSR);  // Set-GID, no group execute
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
    printf("Mandatory Lock Deadlock Demonstration\n");
    printf("(Matching Section 55.4 / Figure 55-7)\n");
    printf("=============================================\n");
    printf("[Main] Created file: %s\n", LOCK_FILE);
    printf("[Main] File has mandatory locking enabled\n");
    printf("[Main] Region A:  bytes 0-99\n");
    printf("[Main] Region B: bytes 100-199\n");
    printf("[Main] Kernel will detect deadlock via EDEADLK\n");
    
    close(fd);
    
    /* Fork child process */
    child_pid = fork();
    
    if (child_pid == -1) 
    {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    
    /* Reopen in both processes 
     * for file i/o (lseek/read/write)
     * prevents race condition*/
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
        unlink(LOCK_FILE);
        printf("\n=============================================\n");
        printf("Demonstration Complete!\n");
        printf("One process got EDEADLK, preventing deadlock\n");
        printf("=============================================\n");
    }
    
    exit(EXIT_SUCCESS);
}

	




