#include "ex4_kv_utils.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

kvp_entry_t kv_store[MAX_ENTRIES];

void generate_owner_id(char *dest, size_t len)
{
    static const char charset[] =
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    FILE *urandom = fopen("/dev/urandom", "rb");
    if (urandom)
    {
        fread(dest, 1, len-1, urandom);
        fclose(urandom);
        for (size_t i = 0; i < len-1; ++i)
            dest[i] = charset[(unsigned char)dest[i] % (sizeof(charset)-1)];
        dest[len-1] = '\0';
        return;
    }
    srand((unsigned int)time(NULL)^getpid());
    for (size_t i = 0; i < len-1; ++i)
        dest[i] = charset[rand() % (sizeof(charset)-1)];
    dest[len-1] = '\0';
}

void init_kv_store()
{
    for (int i = 0; i < MAX_ENTRIES; i++)
    {
        memset(&kv_store[i], 0, sizeof(kvp_entry_t));
        kv_store[i].in_use = 0;
    }
    printf("[SERVER] key-value store initialized (%d max entries)\n", MAX_ENTRIES);
}

int find_entry(const char *key)
{
    for (int i = 0; i < MAX_ENTRIES; i++)
    {
        if (kv_store[i].in_use && strcmp(kv_store[i].key, key) == 0)
        {
            return i;
        }
    }
    return -1;
}

int find_free_slot()
{
    for (int i = 0; i < MAX_ENTRIES; i++)
    {
        if (!kv_store[i].in_use)
        {
            return i;
        }
    }
    return -1;
}

int check_ownership(int entry_index, const char *owner_id)
{
    if (entry_index < 0 || entry_index >= MAX_ENTRIES)
    {
        return 0;
    }
    return strcmp(kv_store[entry_index].owner_id, owner_id) == 0;
}

int parse_message(const char *buffer, protocol_msg_t *msg)
{
    char temp_buffer[BUFFER_SIZE];
    char *token;
    int field = 0;

    if (buffer == NULL || msg == NULL || strlen(buffer) == 0)
    {
        return -1;
    }

    strncpy(temp_buffer, buffer, BUFFER_SIZE-1);
    temp_buffer[BUFFER_SIZE-1] = '\0';

    memset(msg, 0, sizeof(protocol_msg_t));

    token = strtok(temp_buffer, "|");
    while (token != NULL && field < 4)
    {
        token[strcspn(token, "\r\n")] = '\0';
        switch (field)
        {
            case 0: strncpy(msg->command, token, sizeof(msg->command) - 1); break;
            case 1: strncpy(msg->key, token, sizeof(msg->key) - 1); break;
            case 2: strncpy(msg->value, token, sizeof(msg->value) - 1); break;
	    case 3: strncpy(msg->owner_id, token, sizeof(msg->owner_id) - 1); break;
        }
        token = strtok(NULL, "|");
        field++;
    }
    if (field < 2)
    {
        return -1;
    }
    return 0;
}

int format_response(char *buffer, size_t buf_size, const char *status, const char *message)
{
    if (buffer == NULL || status == NULL)
    {
        return -1;
    }
    if (message != NULL)
    {
        snprintf(buffer, buf_size, "%s|%s\n", status, message);
    }
    else
    {
        snprintf(buffer, buf_size, "%s\n", status);
    }
    buffer[buf_size-1] = '\0';
    return 0;
}
