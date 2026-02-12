The original loop 

for (xfrs = 0, bytes = 0; ; xfrs++) {
    if (reserveSem(semid, READ_SEM) == -1)
        errExit("reserveSem");

    if (shmp->cnt == 0)
        break;              // stop when writer indicates EOF

    bytes += shmp->cnt;      // update total bytes transferred
    if (write(STDOUT_FILENO, shmp->buf, shmp->cnt) != shmp->cnt)
        fatal("partial/failed write");

    if (releaseSem(semid, WRITE_SEM) == -1)
        errExit("releaseSem");
}

Here, the check shmp->cnt == 0 happens after acquiring the semaphore.
That’s important. The semaphore ensures:

The reader only reads when the writer has written something.

The writer only writes when the reader has released the semaphore.

This guarantees that shmp->cnt is read after the writer has updated it, 
so the byte count is correct.


The modified loop

for (xfrs = 0, bytes = 0; shmp->cnt != 0; xfrs++, bytes += shmp->cnt) {
    reserveSem(semid, READ_SEM);
    if (write(STDOUT_FILENO, shmp->buf, shmp->cnt) != shmp->cnt)
        fatal("write");
    releaseSem(semid, WRITE_SEM);
}

Problem: The condition shmp->cnt != 0 is now evaluated before 
acquiring the semaphore.

shmp->cnt is shared memory written by the writer.

Without acquiring the semaphore first, the reader could 
read shmp->cnt before the writer has updated it.

This can result in:

Reading stale data, or

Skipping the last block, if the writer has set cnt to 0 
but the reader has not yet seen the update.

The bytes += shmp->cnt could add old or zero values, 
 causing the total bytes reported to be wrong


Key Point 

With shared memory and semaphores, you must always acquire
the semaphore before reading shared memory. Otherwise, 
you risk a race condition:

The reader may read shmp->cnt while the writer is still updating it.

The final byte count can be too low or too high depending on timing.
Correct approach:

Semaphore protects the shared memory access.

Check shmp->cnt after acquiring the semaphore, as in the original code:



Summary:

The modified for loop evaluates the termination condition 
(shmp->cnt != 0) outside the critical section. 
Because shmp->cnt can change asynchronously, 
this leads to incorrect byte counting and possible missed EOF detection.
Always check shared memory state while holding the semaphore.
