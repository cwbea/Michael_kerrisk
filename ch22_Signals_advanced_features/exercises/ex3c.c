How it differs from the sigsuspend() version

No signal handler is needed (we don’t install sigaction at all).

Instead of sigsuspend(), we call sigwaitinfo() which:

Waits synchronously until a blocked signal is delivered.

Returns details in a siginfo_t struct (not used here, but available).

This removes handler overhead → making it faster.


with sigwaitinfo()
Exchanged 1000000  signals in 5.000 seconds
Average time per signal: 5.000 microseconds

with sigsuspend() and signalhandler
Exchanged 1000000  signals in 6.000 seconds
Average time per signal: 6.000 microseconds


sigwaitinfo() is faster because it avoids:

Entering/exiting a signal handler.

Re-blocking/unblocking logic in sigsuspend()
