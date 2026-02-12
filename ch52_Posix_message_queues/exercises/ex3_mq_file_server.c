#include "ex3_mq_file.h"
#include <errno.h>

/* SIGCHLD handler - reaps terminated child processes */
static void grimReaper(int sig)
{
    (void) sig;
    int savedErrno;
    savedErrno = errno; /* Preserve in case of interruption */

    /* Reap all terminated child processes in non-blocking mode */
    while (waitpid(-1, NULL, WNOHANG) > 0)
        continue;

    errno = savedErrno; /* Restore */
}

/* Executed in child process: serve a single client's file request */
static void serveRequest(mqd_t serverQd __attribute__((unused)),
	       	const struct requestMsg *req)
{
    int fd;
    ssize_t numRead;
    char clientQueueName[CLIENT_QUEUE_NAME_SIZE];
    mqd_t clientQd;
    struct typedResponse resp;

    /* Construct unique client name */
    snprintf(clientQueueName, sizeof(clientQueueName), 
        CLIENT_QUEUE_NAME_TEMPLATE, (long)req->clientPid);

    /* Open client's message queue for writing responses */
    clientQd = mq_open(clientQueueName, O_WRONLY);
    if (clientQd == (mqd_t) -1) {
        errMsg("mq_open - client queue");
        return;
    }

    /* Attempt to open requested file */
    fd = open(req->pathname, O_RDONLY);
    if (fd == -1) {
        /* Open failed: send error response to client */
        resp.mtype = RESP_MT_FAILURE;
        snprintf(resp.data, sizeof(resp.data) - 1, 
                 "Couldn't open: %s", strerror(errno));
        resp.data[sizeof(resp.data) - 1] = '\0'; /* Ensure null termination */

        /* Send failure message to client */
        if (mq_send(clientQd, (char *)&resp, 
            sizeof(resp.mtype) + strlen(resp.data) + 1, 0) == -1)
            errMsg("mq_send - failure");

        if (mq_close(clientQd) == -1)
            errMsg("mq_close - client queue");
        return;
    }

    /* File opened successfully; transmit file contents in chunks */
    resp.mtype = RESP_MT_DATA;
    while ((numRead = read(fd, resp.data, sizeof(resp.data))) > 0) {
        /* Send message with RESP_MT_DATA type */
        if (mq_send(clientQd, (char *)&resp, 
                    sizeof(resp.mtype) + numRead, 0) == -1) {
            errMsg("mq_send - file data");
            break;
        }
    }

    /* Check for read error */
    if (numRead == -1)
        errMsg("read - file data");

    /* Send EOF message to signal transmission complete */
    resp.mtype = RESP_MT_END;
    if (mq_send(clientQd, (char *)&resp, sizeof(resp.mtype), 0) == -1)
        errMsg("mq_send - end message");

    if (close(fd) == -1)
        errMsg("close - file");

    if (mq_close(clientQd) == -1)
        errMsg("mq_close - client queue");
}

int main(void)
{
    struct requestMsg req;
    pid_t pid;
    ssize_t msgLen;
    mqd_t serverQd;
    struct mq_attr attr;
    struct sigaction sa;
    char msgBuffer[MAX_MSG_SIZE];

    /* Configure message queue attributes */
    attr.mq_flags = 0;      /* Blocking I/O */
    attr.mq_maxmsg = 10;
    attr.mq_msgsize = MAX_MSG_SIZE;
    attr.mq_curmsgs = 0;

    /* Remove any existing server queue from previous runs */
    mq_unlink(SERVER_QUEUE_NAME);

    // Add this right before mq_open in your server
    printf("Creating server queue with:\n");
    printf("  Name: %s\n", SERVER_QUEUE_NAME);
    printf("  Max messages: %ld\n", (long)attr.mq_maxmsg);
    printf("  Message size: %ld\n", (long)attr.mq_msgsize);
    printf("  Flags: %ld\n", (long)attr.mq_flags);

    // Also check the actual MAX_MSG_SIZE value
    printf("MAX_MSG_SIZE = %lu\n", MAX_MSG_SIZE);

    /* Create server's message queue in read-only mode with read/write permissions */
    serverQd = mq_open(SERVER_QUEUE_NAME, O_CREAT | O_RDONLY, 
                       S_IRUSR | S_IWUSR, &attr);
    if (serverQd == (mqd_t) -1)
        errExit("mq_open - server queue");

    /* Establish SIGCHLD handler to reap terminated child processes */
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART; /* Restart interrupted syscalls */
    sa.sa_handler = grimReaper;

    if (sigaction(SIGCHLD, &sa, NULL) == -1)
        errExit("sigaction");

    printf("Server waiting for requests on %s\n", SERVER_QUEUE_NAME);
    fflush(stdout);

    /* Main server loop: receive requests and spawn child processes */
    for (;;) {
        /* Receive request message from client queue */
        msgLen = mq_receive(serverQd, msgBuffer, MAX_MSG_SIZE, NULL);
        if (msgLen == -1) {
            if (errno == EINTR)
                /* Interrupted by SIGCHLD handler; restart receive */
                continue;
            
            errMsg("mq_receive");
            break;
        }

        /* Copy received message into request structure */
        if (msgLen > (ssize_t)sizeof(struct requestMsg)) {
            fprintf(stderr, "Warning: received message truncated\n");
            msgLen = sizeof(struct requestMsg);
        }
        memcpy(&req, msgBuffer, msgLen);

        /* Fork child process to handle this client's request */
        pid = fork();
        if (pid == -1) {
            errMsg("fork");
            break;
        }

        if (pid == 0) {
            /* Child process: serve the request */
            serveRequest(serverQd, &req);
            _exit(EXIT_SUCCESS);
        }
        /* Parent continues to loop to receive next client request */
    }

    /* Cleanup: remove server message queue and exit */
    if (mq_close(serverQd) == -1)
        errExit("mq_close");

    if (mq_unlink(SERVER_QUEUE_NAME) == -1)
        errExit("mq_unlink");

    exit(EXIT_SUCCESS);
}


