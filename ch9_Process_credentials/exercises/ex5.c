real = X       // original user (non-root, e.g. 1000)
effective = 0  // root privilege from the set-UID program
saved = 0      // saved also root
We ignore fsuid (because it tracks euid).

(a) Suspend and resume the set-user-ID identity
We want to drop root temporarily (switch to real = X), then resume root (restore from saved = 0).

Suspend (drop root temporarily):

seteuid(getuid());     // effective = real = X
Now:

real = X
effective = X
saved = 0
Resume (regain root):

seteuid(0);            // effective = saved = 0
Now:

real = X
effective = 0
saved = 0
Works perfectly, because we can switch between real and saved.

(b) Permanently drop the set-user-ID identity
Here we want to lose root completely, i.e.:

real = X
effective = X
saved = X
That way, root (0) is gone forever.

With setuid() we can do it:

setuid(getuid());    // sets real, effective, and saved to X
After this:

real = X
effective = X
saved = X
→ No way to regain root again.

Summary Table
Operation	System call(s)	Resulting IDs
Suspend root → Resume root	seteuid(getuid()); ... seteuid(0);	Drop to X, then back to root
Permanently drop root	setuid(getuid());	All IDs = X (no root anymore)

Notice the difference with the previous exercise (non-root set-UID program):

There, you could only “suspend” back to the real UID and then restore using the saved nonzero UID.

With root (UID 0), you have more power because the kernel allows privileged switching back and forth.
