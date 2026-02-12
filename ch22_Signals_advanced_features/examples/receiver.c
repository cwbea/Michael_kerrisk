#define _POSIX_C_SOURCE 199309L   // For sigaction with SA_SIGINFO

#include <signal.h>    // For sigaction, siginfo_t
#include <stdlib.h>    // For exit()
#include <unistd.h>    // For write(), getpid(), pause()

// -------------------------------
// Helper: convert integer to string safely (no sprintf)
// -------------------------------
static void int_to_str(int num, char *str, int max_len) {
    // Simple base-10 conversion
    int i = max_len - 1;
    str[i] = '\0';  // Null terminator
    if (num == 0) {
        str[--i] = '0';
    } else {
        while (num > 0 && i > 0) {
            str[--i] = '0' + (num % 10);
            num /= 10;
        }
    }
    // Move string to beginning
    int j = 0;
    while (str[i] != '\0') {
        str[j++] = str[i++];
    }
    str[j] = '\0';
}

// -------------------------------
// Signal handler (async-signal-safe)
// -------------------------------
static void handler(int sig, siginfo_t *info, void *ucontext) 
{
    char numbuf[32];
    int len = 0;

    (void)ucontext;  // unused

    // Write fixed text
    const char *msg1 = "Handler: caught signal ";
    write(STDOUT_FILENO, msg1, 24);

    // Write signal number
    int_to_str(sig, numbuf, sizeof(numbuf));
    while (numbuf[len] != '\0') len++;
    write(STDOUT_FILENO, numbuf, len);

    // Reset len for next number
    len = 0;

    // Write fixed text
    const char *msg2 = ", queued data=";
    write(STDOUT_FILENO, msg2, 14);

    // Write queued integer
    int_to_str(info->si_value.sival_int, numbuf, sizeof(numbuf));
    while (numbuf[len] != '\0') len++;
    write(STDOUT_FILENO, numbuf, len);

    // Newline
    write(STDOUT_FILENO, "\n", 1);
}

int main(void) {
    struct sigaction sa;
    sa.sa_sigaction = handler;   // use 3-arg handler
    sa.sa_flags = SA_SIGINFO;    // so we get siginfo_t
    sigemptyset(&sa.sa_mask);

    if (sigaction(SIGUSR1, &sa, NULL) == -1) {
        write(STDERR_FILENO, "sigaction failed\n", 17);
        exit(EXIT_FAILURE);
    }

    // Print my PID safely with write()
    char numbuf[32];
    int_to_str(getpid(), numbuf, sizeof(numbuf));
    int len = 0;
    while (numbuf[len] != '\0') len++;
    write(STDOUT_FILENO, "Receiver ready. PID=", 21);
    write(STDOUT_FILENO, numbuf, len);
    write(STDOUT_FILENO, "\n", 1);

    // Wait forever
    for (;;) {
        pause();  // Sleep until signal arrives
    }
}

