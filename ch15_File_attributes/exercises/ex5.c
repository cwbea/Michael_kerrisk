The problem is that the umask() system call doesn’t have a “get only” option:

When you call umask(newmask), it always sets the process’s umask to newmask.

But it also returns the old umask value.

So the trick to just read the current umask without changing it is:

Call umask(0) → this sets the umask to 0, but it gives us back the previous value.

Immediately call umask(old_value) → restore the umask to what it was before.

That way, we’ve effectively peeked at the current umask.

simply put , We temporarily change it, grab the old value, then put it back immediately.


helper function that does this

#include <sys/types.h>
#includr <sys/stat.h>

mode_t getumask(void)
{
	mode_t old = umask(0); //this sets umask to 0 and capture the old value
	umask(old);  //this restores the old umask so the process behavior is not changed
	return old;  //returns the old value i.e the real current umask
}
