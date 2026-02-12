#include "ex4_kv_client.h"
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>

void interactive_mode(int client_fd, const char *owner_id)
{ 
    char command[BUFFER_SIZE];
    char command_with_owner[BUFFER_SIZE];

    printf("\n====== Interactive Mode =======\n");
    printf("Commands: ADD|key|value, GET|key, MOD|key|newvalue, DEL|key, LIST, QUIT\n\n");

    while (1)
    {
        printf("> ");
        fflush(stdout);

        if (fgets(command, BUFFER_SIZE, stdin) == NULL)
        {
            break;
        }

        command[strcspn(command, "\n")] = '\0';

        if (strcasecmp(command, "QUIT") == 0 || strcasecmp(command, "EXIT") == 0)
        {
            printf("[CLIENT] Disconnecting...\n");
            break;
        }

        strncpy(command_with_owner, command, BUFFER_SIZE-1);
        command_with_owner[BUFFER_SIZE-1] = '\0';
        append_ownerid(command_with_owner, owner_id);

        if (send_command(client_fd, command_with_owner) < 0)
        {
            break;
        }

        printf("\n");
    }
}

void test_mode(int client_fd, const char *owner_id)
{
    char buf[BUFFER_SIZE];

    printf("\n=====Automated Test Mode =======\n\n");

    printf("Test 1: ADD operation\n");
    snprintf(buf, BUFFER_SIZE, "ADD|username|john_doe");
    append_ownerid(buf, owner_id);
    send_command(client_fd, buf);
    sleep(1);

    printf("\nTest 2: GET operation\n");
    snprintf(buf, BUFFER_SIZE, "GET|username");
    append_ownerid(buf, owner_id);
    send_command(client_fd, buf);
    sleep(1);

    printf("\nTest 3: MODIFY operation (owner)\n");
    snprintf(buf, BUFFER_SIZE, "MOD|username|jane_doe");
    append_ownerid(buf, owner_id);
    send_command(client_fd, buf);
    sleep(1);

    printf("\nTest 4: GET modified value\n");
    snprintf(buf, BUFFER_SIZE, "GET|username");
    append_ownerid(buf, owner_id);
    send_command(client_fd, buf);
    sleep(1);

    printf("\nTest 5: ADD another key\n");
    snprintf(buf, BUFFER_SIZE, "ADD|email|user@example.com");
    append_ownerid(buf, owner_id);
    send_command(client_fd, buf);
    sleep(1);

    printf("\nTest 6: LIST operation\n");
    snprintf(buf, BUFFER_SIZE, "LIST|");
    append_ownerid(buf, owner_id);
    send_command(client_fd, buf);
    sleep(1);

    printf("\nTest 7: ADD duplicate (should fail)\n");
    snprintf(buf, BUFFER_SIZE, "ADD|username|duplicate");
    append_ownerid(buf, owner_id);
    send_command(client_fd, buf);
    sleep(1);

    printf("\nTest 8: GET non-existent key\n");
    snprintf(buf, BUFFER_SIZE, "GET|nonexistent");
    append_ownerid(buf, owner_id);
    send_command(client_fd, buf);
    sleep(1);

    printf("\nTest 9: DELETE operation (owner)\n");
    snprintf(buf, BUFFER_SIZE, "DEL|username");
    append_ownerid(buf, owner_id);
    send_command(client_fd, buf);
    sleep(1);

    printf("\nTest 10: GET deleted key\n");
    snprintf(buf, BUFFER_SIZE, "GET|username");
    append_ownerid(buf, owner_id);
    send_command(client_fd, buf);

    printf("\n========All tests completed=============\n");
}
