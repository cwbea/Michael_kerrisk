#ifndef EX4_KV_CLIENT_H
#define EX4_KV_CLIENT_H

#include <stddef.h>

#define SERVER_IP       "127.0.0.1"
#define SERVER_PORT     5555
#define BUFFER_SIZE     4096
#define OWNER_ID_LEN    32

int connect_to_server(char *owner_id);
int read_owner_id(int client_fd, char *owner_id, size_t owner_id_len);
void append_ownerid(char *command, const char *owner_id);
int send_command(int client_fd, const char *command);
void interactive_mode(int client_fd, const char *owner_id);
void test_mode(int client_fd, const char *owner_id);

#endif
