Step 1:
fd1 = open(file, O_RDWR | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);


Open file for read & write.

O_TRUNC makes the file empty.

Let’s call this open file description A.

Offset starts at 0.

Step 2:
fd2 = dup(fd1);


fd2 is a duplicate of fd1.

Both fd1 and fd2 refer to the same open file description A.

This means they share the same file offset and status flags.

Step 3:
fd3 = open(file, O_RDWR);


This opens the file again separately.

Now we have a new open file description B.

fd3 has its own independent file offset (starting at 0).

Important: fd3 does not share offset with fd1/fd2.

Step 4:
write(fd1, "Hello,", 6);


fd1 writes "Hello," (6 characters) at offset 0.

After writing, the shared offset (for fd1 and fd2) becomes 6.

File content now:

Hello,

Step 5:
write(fd2, "world", 6);


fd2 shares the same offset with fd1.

The shared offset is 6, so "world" is written starting at position 6.

"world" is 5 letters + 1 padding (since we asked 6 bytes).

File content now:

Hello,world\0


(That last \0 is a null byte written because of the 6 count.)

Offset is now at 12 (after writing 6 bytes).

Step 6:
lseek(fd2, 0, SEEK_SET);


Move the shared offset (for both fd1 and fd2) back to 0.

File content does not change yet, only the offset changes.

Current offset (fd1/fd2) = 0.

fd3 still has its own offset = 12.

Step 7:
write(fd1, "HELLO,", 6);


fd1 writes "HELLO," starting at offset 0.

This overwrites the first 6 bytes of the file.

File content now:

HELLO,world\0


Offset (fd1/fd2) is now 6.

fd3 offset is still 12.

Step 8:
write(fd3, "Gidday", 6);


fd3 has its own file offset = 0 (since it was never moved).

"Gidday" overwrites the first 6 bytes (independently).

File content now:

Giddayworld\0


fd3’s offset now = 6.

fd1/fd2’s offset remains 6
