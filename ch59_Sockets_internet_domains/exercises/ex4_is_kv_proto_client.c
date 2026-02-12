#include "ex4_kv_client.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char *argv[])
{ 
    int client_fd;
    int test_flag = 0;
    char owner_id[OWNER_ID_LEN] = {0};

    if (argc > 1 && strcmp(argv[1], "-test") == 0)
    {
        test_flag = 1;
    }

    printf("======== Key-Value Client =======\n");

    client_fd = connect_to_server(owner_id);
    if (client_fd < 0)
    {
        return EXIT_FAILURE;
    }

    if (test_flag)
    {
        test_mode(client_fd, owner_id);
    }
    else
    {
        interactive_mode(client_fd, owner_id);
    }

    close(client_fd);
    printf("[CLIENT] Disconnected\n");

    return EXIT_SUCCESS;
}
