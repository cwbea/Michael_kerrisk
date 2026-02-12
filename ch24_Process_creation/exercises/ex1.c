Each time a process calls fork(), it creates one new process (a child).

After the fork, both the parent and child continue execution from the line after the fork.

So, the number of processes doubles after each fork.

Step 1: First fork()

Start: 1 process (the original program).

After fork(): 2 processes total.

Step 2: Second fork()

Each of the 2 processes calls fork().

Each process creates 1 child → 2 new processes.

Total now: 4 processes.

Step 3: Third fork()

Each of the 4 processes calls fork().

Each process creates 1 child → 4 new processes.

Total now: 8 processes.

 So at the end, there are 8 processes total.

But the question asks:
How many new processes result?

We started with 1 original process.

Ended with 8 total processes.

New processes = 8 - 1 = 7.
