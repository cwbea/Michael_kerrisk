#include "ex4_chat_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/select.h>
#include <sys/time.h>

void fatal_error(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void print_warning(const char *msg)
{
	fprintf(stderr, "Warning: %s\n", msg);
}

//build full queue name: e.g "/chat_alice" from "alice"
void build_queue_name(const char *username, char *queue_name, size_t size)
{
	snprintf(queue_name, size, "%s%s", QUEUE_PREFIX, username);
}

//create a new queue for this user to receive msgs
mqd_t create_queue(const char *username)
{
	char queue_name[64];
	build_queue_name(username, queue_name, sizeof(queue_name));

	//set queue attr
	struct mq_attr attr;
	attr.mq_flags = 0;  //blocking mode
	attr.mq_maxmsg = MAX_QUEUE_SIZE;
	attr.mq_msgsize = sizeof(chat_message_t);
	attr.mq_curmsgs = 0;

	mqd_t queue_desc = mq_open(queue_name, O_CREAT | O_EXCL | O_RDONLY, 0666, &attr);
	if (queue_desc == (mqd_t)-1)
	{
		fatal_error("Failed to create message queue");
	}

	return queue_desc;
}

//open another user's queue to send them messages
mqd_t open_queue(const char *username)
{
	char queue_name[64];
	build_queue_name(username, queue_name, sizeof(queue_name));

	mqd_t queue_desc;
	int retries = 10; //try 10 times
	int retry_delay = 500000;  //500ms
	
	printf("Waiting for '%s' to start...\n", username);

	//retry loop
	for (int i = 0; i < retries; i++)
	{
		queue_desc = mq_open(queue_name, O_WRONLY);
		if (queue_desc != (mqd_t)-1)
		{
			return queue_desc; //success
		}

		//if error is not "file doesn't exist", fail immediately
		if (errno != ENOENT)
		{
			fatal_error("Failed to open recipient's message queue");
		}

		//queue doesn't exist yet - wait and retry
		printf(" Attempt %d/%d: Waiting...\n", i + 1, retries);
		usleep(retry_delay);
	}

	//All retries failed
	fprintf(stderr, "\nError: User '%s' did not start their chat program.\n", username);
	fprintf(stderr, "Make sure '%s' runs: ./ex4_chat %s <someone>\n", username, username);
	exit(EXIT_FAILURE);
}

	
void cleanup_queue(mqd_t queue_desc, const char *username)
{
	char queue_name[64];
	build_queue_name(username, queue_name, sizeof(queue_name));

	if (mq_close(queue_desc) == -1)
	{
		print_warning("Failed to close queue");
	}

	if (mq_unlink(queue_name) == -1)
	{
		print_warning("Failed to unlink queue");
	}
}

//function to send message (msg structure)  to peer
int send_message(mqd_t queue, const char *sender_name, const char *text)
{
	chat_message_t msg;

	//fill in the message structure
	msg.sender_pid = getpid();
	
	strncpy(msg.sender_name, sender_name, sizeof(msg.sender_name) - 1);
	msg.sender_name[sizeof(msg.sender_name) - 1] = '\0';

	strncpy(msg.message_text, text, sizeof(msg.message_text) - 1);
	msg.message_text[sizeof(msg.message_text) - 1] = '\0';

	//send message with priority 0
	if (mq_send(queue, (const char *)&msg, sizeof(msg), 0) == -1)
	{
		print_warning("Failed to send message");
		return -1;
	}

	return 0;
}

//stdin_has_input() uses select() to check if stdin has data
//doesn't wait for input, just checks if it's available (Non-blocking check)
//if no input, it keeps on checking
int stdin_has_input()
{
	//set of file descriptors to monitor
	fd_set readfds;

	struct timeval timeout;

	//clear the file descriptor set
	FD_ZERO(&readfds);

	//add stdin (file descriptor 0) to the set
	FD_SET(STDIN_FILENO, &readfds);

	//set timeout to 0 (poll immediately, don't wait)
	timeout.tv_sec = 0;
	timeout.tv_usec = 0;


	//select() returns number of ready descriptors, 0 if timeout, -1 on error
	return select(STDIN_FILENO + 1, &readfds, NULL, NULL, &timeout) > 0;
}

//receive msg (msg structure)
int receive_message(mqd_t queue, chat_message_t *msg)
{
	struct mq_attr attr;

	//get current queue attributes to check if messages are waiting
	if (mq_getattr(queue, &attr) == -1)
	{
		print_warning("Failed to get queue attributes");
		return -1;
	}

	//check if there any messages in the queue
	if (attr.mq_curmsgs == 0)
	{
		return 0; //no msgs available, not an error
	}

	//receive message (ignore priority)
	unsigned int priority;
	ssize_t bytes_read = mq_receive(queue, (char *)msg, sizeof(chat_message_t), &priority);
	if (bytes_read == -1)
	{
		print_warning("Failed to receive message");
		return -1;
	}

	//verify we received a complete message
	if (bytes_read != sizeof(chat_message_t))
	{
		print_warning("Received incomplete message");
		return -1;
	}

	return 1; //successfully received a message
}

//display msg (msg structure)
void display_message(const chat_message_t *msg)
{
	printf("[%s]: %s\n", msg->sender_name, msg->message_text);
	fflush(stdout);
}

