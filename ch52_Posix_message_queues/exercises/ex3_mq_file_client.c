#include "ex3_mq_file.h"
#include <errno.h>

/* Global variables for cleanup handler */
static mqd_t clientQd;
static char clientQueueName[CLIENT_QUEUE_NAME_SIZE];

/* Cleanup function: removes client's message queue on exit */
static void removeQueue(void)
{
    if (mq_close(clientQd) == -1)
        errMsg("mq_close - client queue");

    if (mq_unlink(clientQueueName) == -1)
        errMsg("mq_unlink - client queue");
}

int main(int argc, char *argv[])
{
    struct requestMsg req;
    struct typedResponse resp;
    mqd_t serverQd;
    ssize_t msgLen, totBytes, dataLen;
    int numMsgs;
    struct mq_attr attr;

    /* Validate command-line arguments */
    if (argc != 2 || strcmp(argv[1], "--help") == 0)
        usageErr("%s pathname\n", argv[0]);

    /* Validate pathname length */
    if (strlen(argv[1]) > sizeof(req.pathname) - 1)
        cmdLineErr("pathname too long (max: %ld bytes)\n", 
                   (long) sizeof(req. pathname) - 1);

    /* Construct unique client queue name using current process PID */
    snprintf(clientQueueName, sizeof(clientQueueName),
             CLIENT_QUEUE_NAME_TEMPLATE, (long) getpid());

    /* Configure attributes for client's message queue */
    attr. mq_flags = 0;      /* Blocking I/O */
    attr.mq_maxmsg = 10;
    attr.mq_msgsize = MAX_MSG_SIZE;
    attr.mq_curmsgs = 0;

    /* Remove any stale client queue from previous runs */
    mq_unlink(clientQueueName);

    /* Create client message queue for receiving responses */
    clientQd = mq_open(clientQueueName, O_CREAT | O_RDONLY, 
                       S_IRUSR | S_IWUSR, &attr);
    if (clientQd == (mqd_t) -1)
        errExit("mq_open - client queue");

    /* Register cleanup function to run at process exit */
    if (atexit(removeQueue) != 0)
        errExit("atexit");
    
    /* Open server's message queue for sending request */
    serverQd = mq_open(SERVER_QUEUE_NAME, O_WRONLY);
    if (serverQd == (mqd_t) -1)
        errExit("mq_open - server queue");

    /* Prepare request message with client's PID and requested pathname */
    req.clientPid = getpid();
    strncpy(req.pathname, argv[1], sizeof(req.pathname) - 1);
    req.pathname[sizeof(req.pathname) - 1] = '\0';  /* Ensure null termination */

    /* Send request to server's message queue */
    if (mq_send(serverQd, (char *)&req, REQUEST_MSG_SIZE, 0) == -1)
        errExit("mq_send - request");

    printf("Client (PID %ld) requesting file: %s\n", (long) getpid(), argv[1]);
    fflush(stdout);

    /* Close server queue (no longer needed after sending request) */
    if (mq_close(serverQd) == -1)
        errExit("mq_close - server queue");

    /* Receive first response from server */
    msgLen = mq_receive(clientQd, (char *)&resp, MAX_MSG_SIZE, NULL);
    if (msgLen == -1)
        errExit("mq_receive - first response");

    /* Check if server failed to open the requested file */
    if (resp. mtype == RESP_MT_FAILURE) {
        printf("Server error: %s\n", resp.data);
        exit(EXIT_FAILURE);
    }

    /* File opened successfully; initialize counters for data reception */
    dataLen = msgLen - sizeof(int);  /* Subtract mtype size */
    totBytes = dataLen;
    numMsgs = 1;

    printf("Receiving file data.. .\n\n");
    printf("---BEGIN FILE CONTENT---\n");
    
    /* Write first data chunk to stdout */
    if (dataLen > 0)
        if (fwrite(resp.data, 1, dataLen, stdout) != (size_t)dataLen)
            errExit("fwrite - first chunk");

    /* Loop to receive remaining file data messages from server */
    for (;;) {
        /* Receive next message from client queue */
        msgLen = mq_receive(clientQd, (char *)&resp, MAX_MSG_SIZE, NULL);
        if (msgLen == -1)
            errExit("mq_receive - file data");

        /* Check for end-of-file marker */
        if (resp.mtype == RESP_MT_END) {
            break;
        }

        /* Calculate data length (excluding mtype field) */
        dataLen = msgLen - sizeof(int);
        
        /* Write data chunk to stdout */
        if (dataLen > 0) {
            if (fwrite(resp.data, 1, dataLen, stdout) != (size_t)dataLen)
                errExit("fwrite - data chunk");
            fflush(stdout);
        }

        /* Accumulate statistics */
        totBytes += dataLen;
        numMsgs++;
    }

    /* Display file transfer statistics */
    printf("\n---END FILE CONTENT---\n\n");
    printf("==========================================\n");
    printf("File transfer complete\n");
    printf("==========================================\n");
    printf("Total bytes received: %ld\n", (long) totBytes);
    printf("Total messages: %d\n", numMsgs);
    printf("Average bytes/message: %.2f\n", numMsgs > 0 ?  (double)totBytes / numMsgs : 0.0);
    printf("==========================================\n");

    exit(EXIT_SUCCESS);
}

