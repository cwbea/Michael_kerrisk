#include "ex4_chat_common.h"
#include "ex4_chat_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

static mqd_t my_queue = (mqd_t)-1;  //-1 indicates invalid/unintialised
static mqd_t  peer_queue = (mqd_t)-1;
static char my_username[32];

//signal handler for graceful shutdown (ctrl+c)
void handle_shutdown(int sig)
{
	(void) sig;
	printf("\n\nShutting down chat...\n");

	//close and cleanup my queue
	if (my_queue != (mqd_t)-1)
	{
		cleanup_queue(my_queue, my_username);
	}

	//close peer's queue (but don't unlink - they own it)
	if (peer_queue != (mqd_t)-1)
	{
		mq_close(peer_queue);
	}

	exit(EXIT_SUCCESS);
}


int main(int argc, char *argv[])
{
	char peer_username[32];
	char input_buffer[MAX_MSG_SIZE];
	chat_message_t incoming_msg;

	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s <your username> <peer username>\n", argv[0]);
		fprintf(stderr, "Example: %s alice bob\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	//copy usernames to our variables
	strncpy(my_username, argv[1], sizeof(my_username) - 1);
	my_username[sizeof(my_username) - 1] = '\0';

	strncpy(peer_username, argv[2], sizeof(peer_username) - 1);
	peer_username[sizeof(peer_username) - 1] = '\0';

	//register signal handler for clean shutdown on ctrl+c
	signal(SIGINT, handle_shutdown);

	//create my queue to receive messages
	printf("Creating queue for user '%s'...\n", my_username);
	my_queue = create_queue(my_username);
	printf("Queue created successfully\n");

	//open peer's queue to send messages
	printf("Connecting to user '%s'...\n", peer_username);
	peer_queue = open_queue(peer_username);
	printf("Connected successfully\n\n");

	printf("===Chat started with %s ===\n", peer_username);
	printf("Type your messages and press Enter. press ctrl+c to exit.\n\n");
	
	while (1)
	{
		//check if user has typed something
		if (stdin_has_input())
		{
			//read user input from stdin
			//remove newline character at the end
			if (fgets(input_buffer, sizeof(input_buffer), stdin) != NULL)
			{
				size_t len = strlen(input_buffer);

				if (len > 0 && input_buffer[len - 1] == '\n')
				{
					input_buffer[len - 1] = '\0';
				}
			
				//only send non-empty messages
				if (strlen(input_buffer) > 0)
				{
					send_message(peer_queue, my_username, input_buffer);
				}
			}
		}
		
		//check if we received any messages from peer
		int result = receive_message(my_queue, &incoming_msg);
		if (result == 1) 
		{
			display_message(&incoming_msg);
		}

		//small sleep to prevent busy-waiting (consuming 100% CPU)
		usleep(10000); 
	
	} 	//loop ends here (but unreachable)  

	return 0;
}



