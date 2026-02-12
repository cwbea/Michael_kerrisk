#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/msg.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void errMsg(const char *msg)
{
	fprintf(stderr, "%s: %s\n", msg, strerror(errno));
}

int main(void)
{
	int maxind, ind, msqid;
	struct msqid_ds ds;
	struct msginfo msginfo;

	//obtain size of kernel 'entries' array
	maxind = msgctl(0, MSG_INFO, (struct msqid_ds *) &msginfo);
	if (maxind == -1)
		errExit("msgctl-MSG_INFO");

	printf("maxind: %d\n\n", maxind);
	
	printf("index id	key		messages\n");

	//retrieve and display info from each element of entries array
	for (ind = 0; ind <= maxind; ind++)
	{
		msqid = msgctl(ind, MSG_STAT, &ds);
		if (msqid == -1)
		{
			//if queue is invalid or permission denied, skip it
			if (errno != EINVAL && errno != EACCES)
				errMsg("msgctl-MSG_STAT");
			continue;
		}

		//print queue info
		printf("%4d %8d 0x%08lx %7ld\n", ind, msqid, 
				                 (unsigned long) ds.msg_perm.__key,
						 (long) ds.msg_qnum);
	}

	exit(EXIT_SUCCESS);
}
