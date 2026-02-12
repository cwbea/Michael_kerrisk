The process starts with real = X, effective = Y, saved = Y

X ≠ 0 (so not privileged root)

Y ≠ 0 (so the set-user-ID program has some other UID, not root).

We ignore the file-system UID (since it follows the effective UID).

Part (a): Suspend and resume the set-user-ID identity

 That means:

Temporarily switch effective UID → X (the real UID).

Later, switch effective UID → Y (the saved UID).

Using setuid()

Problem: setuid() changes real, effective, and saved all together (when unprivileged).

If we call setuid(X), we lose Y permanently (saved UID = X).
 Not usable for suspend/resume.

Using seteuid()

seteuid(X); → effective = X (real = X, saved = Y remains).

seteuid(Y); → effective = Y (back to saved).
 Works fine.

Using setreuid()

setreuid(-1, X); → change only effective to X.

setreuid(-1, Y); → change effective back to Y.
 Works fine.

Using setresuid()

setresuid(-1, X, -1); → change only effective.

setresuid(-1, Y, -1); → change back.
 Works fine.

Answer for (a):

seteuid(X); … seteuid(Y);

setreuid(-1, X); … setreuid(-1, Y);

setresuid(-1, X, -1); … setresuid(-1, Y, -1);

(But not setuid() because it overwrites saved UID).

Part (b): Permanently drop the set-user-ID identity

 That means:

Get rid of Y completely.

Make real, effective, and saved all equal to X.

After this, the program can’t regain Y.

Using setuid()

setuid(X); → sets real = X, effective = X, saved = X.
 Perfect for permanent drop.

Using seteuid()

seteuid(X); only changes effective.

Real = X, saved = Y remain unchanged.

The program could later switch back to Y.
 Not permanent.

Using setreuid()

setreuid(X, X); → sets real = X, effective = X.

On Linux, this also clears saved = X.
 Works for permanent drop.

Using setresuid()

setresuid(X, X, X); → sets all three to X.
 Works for permanent drop.

Answer for (b):

setuid(X);

setreuid(X, X);

setresuid(X, X, X);

(Not seteuid(X); since it’s reversible).

Final Summary

(a) Suspend/resume: use seteuid(), setreuid(-1, …), or setresuid(-1, …, -1)

(b) Permanent drop: use setuid(X), setreuid(X, X), or setresuid(X, X, X)
