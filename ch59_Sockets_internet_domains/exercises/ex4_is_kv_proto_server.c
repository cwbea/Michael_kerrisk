#include "ex4_kv_proto.h"
#include "ex4_kv_utils.h"
#include "ex4_kv_ops.h"
#include "ex4_kv_signal.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>


pthread_mutex_t store_mutex = PTHREAD_MUTEX_INITIALIZER;
volatile sig_atomic_t server_running = 1;
int global_server_fd = -1;

void process_command(protocol_msg_t *msg, client_info_t *client_info, 
		char *response, size_t resp_size)
{
    if (strcmp(msg->command, CMD_ADD) == 0)
    {
        kv_add(msg, client_info, response, resp_size);
    }
    else if (strcmp(msg->command, CMD_GET) == 0)
    {
        kv_get(msg, response, resp_size);
    }
    else if (strcmp(msg->command, CMD_DELETE) == 0)
    {
        kv_delete(msg, client_info, response, resp_size);
    }
    else if (strcmp(msg->command, CMD_MODIFY) == 0)
    {
        kv_modify(msg, client_info, response, resp_size);
    }
    else if (strcmp(msg->command, CMD_LIST) == 0)
    {
        kv_list(response, resp_size);
    }
    else
    {
        format_response(response, resp_size, RESP_ERROR, "Unknown command");
    }
}

void *handle_client(void *arg)
{ 
    client_info_t *client_info = (client_info_t *)arg;
    char buffer[BUFFER_SIZE];
    char response[BUFFER_SIZE];
    protocol_msg_t msg;
    ssize_t bytes_received;

    //send owner_id immediately after the connection is established
    send(client_info->client_fd, client_info->owner_id,
        strlen(client_info->owner_id), 0);

    printf("[CLIENT %s:%d] Connected\n", client_info->client_ip, client_info->client_port);

    while (1)
    { 
        memset(buffer, 0, BUFFER_SIZE);
        memset(response, 0, BUFFER_SIZE);

        bytes_received = recv(client_info->client_fd, buffer, BUFFER_SIZE - 1, 0);
        if (bytes_received <= 0)
        { 
            if (bytes_received == 0)
            { 
                printf("[CLIENT %s:%d] Disconnected\n", 
				client_info->client_ip, client_info->client_port);
            }
            else
            { 
                perror("Recv error");
            }
            break;
        }

        buffer[bytes_received] = '\0';
        printf("[CLIENT %s:%d] Received: %s", 
			client_info->client_ip, client_info->client_port, buffer);

        if (parse_message(buffer, &msg) != 0)
        {
            format_response(response, BUFFER_SIZE, RESP_ERROR, "Invalid message format");
        }
        else
        {
            process_command(&msg, client_info, response, BUFFER_SIZE);
        }

        if (send(client_info->client_fd, response, strlen(response), 0) < 0)
        {
            perror("Send error");
            break;
        }
    }

    close(client_info->client_fd);
    free(client_info);
    pthread_exit(NULL);
}

int create_server_socket()
{ 
    int server_fd;
    struct sockaddr_in server_addr;
    int opt = 1;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0)
    {
        perror("Socket creation failed");
        return -1;
    }
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
    {
        perror("Setsockopt failed");
        close(server_fd);
        return -1;
    }
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERVER_PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Bind failed");
        close(server_fd);
        return -1;
    }
    if (listen(server_fd, SERVER_BACKLOG) < 0)
    {
        perror("Listen failed");
        close(server_fd);
        return -1;
    }
    printf("[SERVER] listening on port %d\n", SERVER_PORT);
    return server_fd;
}

void run_server(int server_fd)
{ 
    struct sockaddr_in client_addr;
    socklen_t client_addr_len;
    int client_fd;
    pthread_t thread_id;
    printf("[SERVER] Ready to accept connections\n");

    while (server_running)
    { 
        client_addr_len = sizeof(client_addr);
        client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_addr_len);

        if (client_fd < 0)
        {
            if (!server_running)
            {
                break;
            }
            perror("Accept failed");
            continue;
        }
        client_info_t *client_info = malloc(sizeof(client_info_t));
        if (client_info == NULL)
        {
            perror("malloc failed");
            close(client_fd);
            continue;
        }
        client_info->client_fd = client_fd;
        generate_owner_id(client_info->owner_id, OWNER_ID_LEN);

        inet_ntop(AF_INET, &client_addr.sin_addr, client_info->client_ip, INET_ADDRSTRLEN);
        client_info->client_port = ntohs(client_addr.sin_port);

        if (pthread_create(&thread_id, NULL, handle_client, client_info) != 0)
        {
            perror("Thread creation failed");
            close(client_fd);
            free(client_info);
            continue;
        }
        pthread_detach(thread_id);
    }
    printf("[SERVER] Stopped accepting new connections\n");
}

int main()
{ 
    printf("====== Key-Value Network Server =======\n");

    setup_signal_handlers();

    global_server_fd = create_server_socket();
    if (global_server_fd < 0)
    { 
        return EXIT_FAILURE;
    }

    init_kv_store();

    printf("[SERVER] starting main (infinite) loop...\n");
    run_server(global_server_fd);

    printf("[SERVER] Cleaning up...\n");
    if (global_server_fd != -1)
    {
        close(global_server_fd);
    }

    pthread_mutex_destroy(&store_mutex);

    printf("[SERVER] Shutdown complete\n");

    return EXIT_SUCCESS;
}
