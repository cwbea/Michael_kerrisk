#include "ex4_kv_signal.h"
#include <signal.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>

extern int global_server_fd;
extern volatile sig_atomic_t server_running;

void signal_handler(int signum)
{ 
    printf("\n[SERVER] Received signal %d, shutting down gracefully...\n", signum);
    server_running = 0;
    if (global_server_fd != -1)
    { 
        close(global_server_fd);
        global_server_fd = -1;
    }
    
}

void setup_signal_handlers()
{ 
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = signal_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
    signal(SIGPIPE, SIG_IGN);

    printf("[SERVER] Signal handlers configured\n");
}
