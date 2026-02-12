What the rule says

A process can’t open an already-running executable for writing.

If one tries open("longrunner", O_WRONLY | O_TRUNC), while longrunner is running, you’ll get:

-1, errno = ETXTBSY   // "Text file busy"


This prevents the running program image from being corrupted while the kernel is executing it.

 What really happens when one recompile

When you do:

$ cc -o longrunner longrunner.c


one might think the compiler just opens the existing file longrunner and writes over it.
But that’s not what actually happens.

Instead:

cc (or really the linker, ld) creates a new temporary file (e.g. /tmp/ccXYZ).

It writes the new executable into that temporary file.

When done, it calls rename("tempfile", "longrunner").

Why this works

The rename() system call doesn’t overwrite the contents of the existing file.
Instead, it replaces the directory entry:

The old file longrunner (the one being executed) is still there, but it’s no longer linked to the
name "longrunner".

Its inode reference count drops by 1 (but not to 0, because the running process is still using it).

It will only actually be removed once no process has it open anymore.

The new file (the fresh executable) is now linked to the name "longrunner", with a new inode number.

So:

The background process keeps using the old inode.

New invocations of ./longrunner will use the new inode (new binary).

Proof with ls -li

If one runs:

ls -li longrunner


before and after recompiling, you’ll see the inode number changes.
That’s because it’s now a completely different file object on disk.

In summary

It works because:

The old executable is not overwritten in-place (which would be forbidden with ETXTBSY).

Instead, a new file is created and atomically renamed, so the running program keeps executing the old inode while the new executable gets a new inode and a new name link.
