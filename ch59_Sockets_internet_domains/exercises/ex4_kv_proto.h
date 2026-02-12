#ifndef EX4_KV_PROTO_H
#define EX4_KV_PROTO_H

#include <netinet/in.h>

#define SERVER_PORT     5555
#define SERVER_BACKLOG  5
#define BUFFER_SIZE     4096
#define MAX_KEY_LEN     256
#define MAX_VALUE_LEN   1024
#define MAX_ENTRIES     1000
#define OWNER_ID_LEN    32

// protocol commands
#define CMD_ADD    "ADD"
#define CMD_GET    "GET"
#define CMD_DELETE "DEL"
#define CMD_MODIFY "MOD"
#define CMD_LIST   "LIST"

// responses
#define RESP_OK        "OK"
#define RESP_ERROR     "ERROR"
#define RESP_NOTFOUND  "NOTFOUND"
#define RESP_EXISTS    "EXISTS"
#define RESP_DENIED    "DENIED"
#define RESP_FULL      "FULL"

typedef struct
{
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
    char owner_id[OWNER_ID_LEN];
    char owner_ip[INET_ADDRSTRLEN];
    int owner_port;
    int in_use;
} kvp_entry_t;

typedef struct
{
    char command[16];
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
    char owner_id[OWNER_ID_LEN];
} protocol_msg_t;

typedef struct
{
    int client_fd;
    char owner_id[OWNER_ID_LEN];
    char client_ip[INET_ADDRSTRLEN];
    int client_port;
} client_info_t;

#endif // EX4_KV_PROTO_H
