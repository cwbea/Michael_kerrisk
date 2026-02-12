1. ./t_nanosleep 60 0 &

while true; do kill -INT 1037640; done

program Slept for: 65.263774 secs

./t_mod_nanosleep 60 0 &

while true; do kill -INT 1044171;  done

Slept for: 60.000109 secs


the t_nanosleep.c program sleeps longer because signals keep interrupting and retries add overhead.

the t_mod_nanosleep.c program sleeps approximately exactly 60s because interruptions are correctly
handled with remainder time.
