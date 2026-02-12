#include "ex4_kv_client.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <strings.h>

int read_owner_id(int client_fd, char *owner_id, size_t owner_id_len)
{ 
    ssize_t n = recv(client_fd, owner_id, owner_id_len-1, 0);
    if(n <= 0)
    { 
        perror("Failed to receive owner_id");
        return -1;
    }
    owner_id[n] = '\0';
    printf("[CLIENT] Your owner_id token: %s\n", owner_id);
    return 0;
}

int connect_to_server(char *owner_id)
{ 
    int client_fd;
    struct sockaddr_in server_addr;

    client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_fd < 0)
    { 
        perror("Socket creation failed");
        return -1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);

    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0)
    { 
        perror("Invalid address");
        close(client_fd);
        return -1;
    }

    if (connect(client_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    { 
        perror("Connection failed");
        close(client_fd);
        return -1;
    }

    printf("[CLIENT] Connected to server %s:%d\n", SERVER_IP, SERVER_PORT);

    if(read_owner_id(client_fd, owner_id, OWNER_ID_LEN) != 0)
    { 
        close(client_fd);
        return -1;
    }

    return client_fd;
}

void append_ownerid(char *command, const char *owner_id)
{
    if(strncmp(command, "ADD|", 4) == 0 ||
       strncmp(command, "DEL|", 4) == 0 ||
       strncmp(command, "MOD|", 4) == 0)
    {
        size_t len = strlen(command);
        if(len > 0 && command[len-1] == '\n') command[len-1]=0;

        strncat(command, "|", BUFFER_SIZE-strlen(command)-1);
        strncat(command, owner_id, BUFFER_SIZE-strlen(command)-1);
        strncat(command, "\n", BUFFER_SIZE-strlen(command)-1);
    }
    else
    {
        if(command[strlen(command)-1] != '\n')
            strncat(command, "\n", BUFFER_SIZE-strlen(command)-1);
    }
}

int send_command(int client_fd, const char *command)
{
    char response[BUFFER_SIZE];
    ssize_t bytes_sent, bytes_received;

    bytes_sent = send(client_fd, command, strlen(command), 0);
    if (bytes_sent < 0)
    { 
        perror("send failed");
        return -1;
    }

    printf("[CLIENT] Sent: %s", command);

    memset(response, 0, BUFFER_SIZE);
    bytes_received = recv(client_fd, response, BUFFER_SIZE - 1, 0);
    if (bytes_received < 0)
    { 
        perror("Receive failed");
        return -1;
    }

    if (bytes_received == 0)
    { 
        printf("[CLIENT] Server closed connection\n");
        return -1;
    }

    response[bytes_received] = '\0';
    printf("[CLIENT] Response: %s\n", response);

    return 0;
}
