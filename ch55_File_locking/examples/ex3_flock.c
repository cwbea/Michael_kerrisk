#include <sys/file.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
	int fd1;
	int fd_dup;
	int fd2;
	pid_t pid;


	printf("===Testing flock() semantics ===\n\n");

	fd1 = open("test_lock.txt", O_RDWR | O_CREAT, 0666);
	if (fd1 == -1)
	{
		perror("Failed to open test_lock.txt");
		exit(EXIT_FAILURE);
	}

	printf("Step 1: Created file with fd1 = %d\n", fd1);

	if (flock(fd1, LOCK_EX) == -1)
	{
		perror("flock(fd1, LOCK_EX) failed");
		exit(EXIT_FAILURE);
	}

	printf("Step 1: Succesfully acquired exclusive lock via fd1\n\n");

	//duplicate fd1 and verify shared lock
	fd_dup = dup(fd1);
	if (fd_dup == -1)
	{
		perror("dup(fd1) failed");
		exit(EXIT_FAILURE);
	}

	printf("Step 2: Duplicated fd1 using dup(), got fd_dup = %d\n", fd_dup);
    	printf("        fd1 and fd_dup refer to the SAME open file description\n");
        printf("        Therefore, they share the SAME lock\n\n");

	printf("Step 2: Unlocking via fd_dup...\n");
	if (flock(fd_dup, LOCK_UN) == -1)
	{
		perror("flock(fd_dup, LOCK_UN) failed");
		exit(EXIT_FAILURE);
	}

	printf("Step 2: Successfully unlocked via fd_dup (proves shared lock)\n");


	//re-lock via fd1 for next steps
	if (flock(fd1, LOCK_EX) == -1)
	{
		perror("flock(fd1, LOCK_EX) failed");
		exit(EXIT_FAILURE);
	}

	printf("Step 2: Re-locked via fd1 for next tests\n\n");
	//open the same file again using open()
	//this creates a NEW open file description (indepedent of fd1)
	fd2 = open("test_lock.txt", O_RDWR);
	if (fd2 == -1)
	{
		perror("Failed to open test_lock.txt again");
		exit(EXIT_FAILURE);
	}

	printf("Step 3: opened the same file again with open(), got fd2 = %d\n", fd2);
	printf("        fd2 refers to a NEW open file description\n");
        printf("        Therefore, fd2 has an INDEPENDENT lock from fd1\n\n");

	//try to acquire exclusive lock via fd2
	//should fail (or block) because fd1 already holds an exclusive lock
	printf("Step 3: Attempting to acquire EXCLUSIVE lock on fd2...\n");
        printf("        (Using LOCK_NB to avoid blocking)\n");

	if (flock(fd2, LOCK_EX | LOCK_NB) == -1)
	{
		if (errno == EWOULDBLOCK)
		{
			printf("Step 3: flock(fd2, LOCK_EX) FAILED with EWOULDBLOCK\n");
			printf("This proves fd2 is INDEPEDENT from fd1\n");
			printf("fd1's lock blocks fd2 from locking\n");
			printf("A process CAN lock itself out using flock()!\n\n");
		}
		else
		{
			//other reason for failure
			perror("flock(fd2, LOCK_EX | LOCK_NB) failed");
			exit(EXIT_FAILURE);
		}
	}
	else
	{
		printf("Step 3: ERROR - fd2 acquired lock (unexpected!)\n");
		exit(EXIT_FAILURE);
	}

	close(fd2);	//fd2 no longer needed

	
	//fork child: verify child inherits lock
	printf("Step 4: Forking a child process...\n");

	pid = fork();

	if (pid == -1)
	{
		perror("fork failed");
		exit(EXIT_FAILURE);
	}

	if (pid == 0)
	{
		printf("[CHILD %d] I am the child process\n", getpid());
		printf("[CHILD %d] I inherited fd1 = %d and fd_dup = %d from parent\n",
			getpid(), fd1, fd_dup);
		printf("[CHILD %d] These refer to the same open file descriptions as parent\n",
			getpid());
		printf("[CHILD %d] Therefore, I share the SAME lock as parent\n\n", getpid());

		//test: Child unlocks via fd1
		//this should release the parent's lock (because they both share it)
		printf("[CHILD %d] Unlocking via fd1...\n", getpid());
		if (flock(fd1, LOCK_UN) == -1)
		{
			perror("[CHILD] flock(fd1, LOCK_UN) failed");
			exit(EXIT_FAILURE);
		}

		printf("[CHILD %d] successfully unlocked via fd1\n", getpid());
		printf("[CHILD %d] This released the lock shared with parent!\n", getpid());
		printf("[CHILD %d] (Parent's lock is now gone)\n\n", getpid());

		exit(EXIT_SUCCESS);
	}
	else
	{
		printf("[PARENT %d] Forked child with PID %d\n", getpid(), pid);
                printf("[PARENT %d] Child inherited my file descriptors\n", getpid());
                printf("[PARENT %d] Child shares my lock on fd1\n\n", getpid());

		//wait for child to finish (and unlock)
		wait(NULL);

                printf("[PARENT %d] Child has exited\n", getpid());
                printf("[PARENT %d] Verifying that child released the shared lock...\n\n",
		       getpid());

		// Test: Try to lock again
                // If child successfully unlocked, this should succeed
		if (flock(fd1, LOCK_EX | LOCK_NB) == -1)
		{
			perror("[PARENT] flock(fd1, LOCK_EX) failed - lock still held? ");
			exit(EXIT_FAILURE);
		}

                printf("[PARENT %d] Successfully re-locked fd1 for step5\n", getpid());
                printf("[PARENT %d] This proves child released the shared lock\n\n", getpid());		}

	 //test lock release with multiple duplicates
	 printf("Step 5: Testing lock release with multiple duplicate descriptors\n");
         printf("        Current state: fd1 and fd_dup both refer to same lock\n\n");

	 // We have fd1 (locked) and fd_dup (duplicate of fd1)
         // Both refer to the same open file description and same lock
	 printf("Step 5a: Closing fd1 (but fd_dup is still open)...\n");
         close(fd1);
         printf("        fd1 closed, but fd_dup still refers to the lock\n");
         printf("        Lock should still be held (not released yet)\n\n");

	 // Verify lock is still held by trying to acquire it via a new open
         fd2 = open("test_lock.txt", O_RDWR);
         if (fd2 == -1) 
	 {
		 perror("Failed to open test_lock.txt");
        	exit(EXIT_FAILURE);
    	 }

	 printf("Step 5b:  Opened file again as fd2, trying to lock it...\n");
         if (flock(fd2, LOCK_EX | LOCK_NB) == -1) 
	 {
		 if (errno == EWOULDBLOCK) 
		 {
			 printf("        *** fd2 CANNOT lock (EWOULDBLOCK) ***\n");
                         printf("        This proves the lock is STILL HELD via fd_dup\n");
                         printf("        (Even though fd1 was closed)\n\n");
        	} 
		else 
		{
			perror("flock(fd2, LOCK_EX | LOCK_NB) failed");
            		exit(EXIT_FAILURE);
        	}
    	} 
	else 
	{
		printf("        ERROR: fd2 acquired lock (unexpected! )\n");
        	exit(EXIT_FAILURE);
    	}

	printf("Step 5c: Now closing fd_dup (the last duplicate)...\n");
    	close(fd_dup);
    	printf("        All duplicates now closed\n");
   	printf("        Lock should now be RELEASED\n\n");

	printf("Step 5d: Trying to lock via fd2 again...\n");
    	if (flock(fd2, LOCK_EX | LOCK_NB) == -1) 
	{
		perror("flock(fd2, LOCK_EX | LOCK_NB) failed");
        	printf("        ERROR: Lock still held (unexpected! )\n");
        	exit(EXIT_FAILURE);
    	}

	printf("        *** fd2 SUCCESSFULLY locked!  ***\n");
   	printf("        This proves the lock was RELEASED\n");
    	printf("        when ALL duplicates were closed\n\n");

	// ============ FINAL SUMMARY ============

    	printf("=== ALL TESTS COMPLETE ===\n\n");
    	printf("Summary of verified flock() semantics:\n");
    	printf("1.  Locks are associated with open file descriptions\n");
    	printf("2. Duplicated descriptors (via dup) share the same lock\n");
   	printf("3. Separate open() calls create independent locks\n");
    	printf("4. A process CAN lock itself out with flock()\n");
    	printf("5. Child processes inherit and share parent's locks\n");
    	printf("6. Locks are released only when ALL duplicates are closed\n\n");

    	// Clean up
    	close(fd2);
    
	exit(EXIT_SUCCESS);
}

	 
	 
	 









