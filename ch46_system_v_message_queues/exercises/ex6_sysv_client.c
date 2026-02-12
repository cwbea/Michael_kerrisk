#include "ex6_sysv_chat.h"


int my_qid;



void cleanup_queue(int my_qid)
{
	if (msgctl(my_qid, IPC_RMID, NULL) == -1)
	{
		perror("msgctl");
	}
	else
	{
		printf("\nQueue removed successfully.\n");
	}
}
	
void send_message(int dest_qid, pid_t sender_pid, const char *name, int my_qid)
{
	struct chatMsg msg;

	msg.mtype = sender_pid; //we'll override before sending

	msg.senderPid = sender_pid;
	strcpy(msg.senderName, name);

	while (1)
	{
		printf("Enter message: ");
		fgets(msg.text, TEXT_SIZE, stdin);

		//if user types "exit", break out
		if (strncmp(msg.text, "exit", 4) == 0)
		{
			printf("Exiting chat...\n");
			cleanup_queue(my_qid);
			exit(0);
		}

		
		//user provides receiver's PID for message type
		printf("Enter receiver's PID: ");
		long receiver_pid;
		scanf("%ld", &receiver_pid);
		getchar();

		msg.mtype = receiver_pid; //message type = receiver's PID

		//send the msg to the destination queue
		if (msgsnd(dest_qid, &msg, sizeof(struct chatMsg) - sizeof(long), 0) 
				== -1)
		{
			perror("msgsnd");
			exit(EXIT_FAILURE);
		}

		printf("Message sent to PID %ld!\n", receiver_pid);
	}
}


void receive_message(int my_qid, pid_t my_pid)
{
	struct chatMsg msg;

	while (1)
	{
		//wait (block) until a message is received 
		if (msgrcv(my_qid, &msg, sizeof(struct chatMsg) - sizeof(long),
				       	my_pid, 0) == -1)
		{
			perror("msgrcv");
			exit(EXIT_FAILURE);
		}

		printf("\n[%s@PID %d]: %s\n", msg.senderName, msg.senderPid, msg.text);

		//handle exit message from sender
		if (strncmp(msg.text, "exit", 4) == 0)
		{
			printf("[%s@PID %d] has left the chat.\n", msg.senderName,
					                           msg.senderPid);
			cleanup_queue(my_qid);
			exit(0);
		}
	}
}


void handle_sigint(int sig)
{
	(void) sig;

	cleanup_queue(my_qid);
	exit(0);
}

	
int main()
{
	key_t key;
	int dest_qid;
	pid_t my_pid, pid;
	char username[32];

	//create a unique key for this client using its PID
	key = ftok("/tmp", getpid() & 0xff);
	if (key == -1)
	{
		perror("ftok");
		exit(EXIT_FAILURE);
	}

	//create or get the msg queue for this client
	my_qid = msgget(key, IPC_CREAT | 0600);
	if (my_qid == -1)
	{
		perror("msgget");
		exit(EXIT_FAILURE);
	}

	signal(SIGINT, handle_sigint);

	printf("Your queue ID: %d\n", my_qid);
	printf("Enter destination queue ID: ");
	scanf("%d", &dest_qid);
	getchar(); //remove newline

	printf("Enter your username: ");
	fgets(username, sizeof(username), stdin);
	username[strcspn(username, "\n")] = '\0';  //remove newline

	my_pid = getpid();
	printf("Your PID: %d\n", my_pid);
	pid = fork();
	
	if (pid == 0)
	{
		//child: keep receiving using parent's PID as the message type
		receive_message(my_qid, my_pid);
	}
	else
	{
		//parent: keep sending
		send_message(dest_qid, my_pid, username, my_qid);
	}

	return 0;
}
		
