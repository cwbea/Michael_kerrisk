demo_SIGWINCH.c

Monitoring changes in the terminal window size
–––––––––––––––––––––––––––––––––––––––––––––––––––––– tty/demo_SIGWINCH.c
// Include signal handling interfaces
#include <signal.h>

// Include terminal control definitions
#include <termios.h>

// Include ioctl and window size support
#include <sys/ioctl.h>

// Include TLPI error handling helpers
#include "tlpi_hdr.h"

// Signal handler for window size changes
static void
// Handle SIGWINCH signal
sigwinchHandler(int sig)
{
 	// Signal parameter unused
}

// Program entry point
int
// Main function arguments
main(int argc, char *argv[])
{
 	// Structure holding window size
 	struct winsize ws;

 	// Structure for signal action setup
 	struct sigaction sa;

 	// Initialize empty signal mask
 	sigemptyset(&sa.sa_mask);

 	// No special signal handling flags
 	sa.sa_flags = 0;

 	// Assign SIGWINCH handler function
 	sa.sa_handler = sigwinchHandler;

 	// Install SIGWINCH signal handler
 	if (sigaction(SIGWINCH, &sa, NULL) == -1)
 		// Exit if sigaction fails
 		errExit("sigaction");

 	// Infinite loop waiting for signals
 	for (;;)
 	{
 		// Suspend until signal is received
 		pause();

 		// Query current terminal window size
 		if (ioctl(STDIN_FILENO, TIOCGWINSZ, &ws) == -1)
 			// Exit if ioctl fails
 			errExit("ioctl");

 		// Print updated terminal dimensions
 		printf("Caught SIGWINCH, new window size: "
 		       "%d rows * %d columns\n",
 		       ws.ws_row, ws.ws_col);
 	}
}
