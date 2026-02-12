#include "ex4_kv_ops.h"
#include "ex4_kv_utils.h"
#include <pthread.h>
#include <stdio.h>
#include <string.h>

extern pthread_mutex_t store_mutex;

int kv_add(const protocol_msg_t *msg, client_info_t *client_info, 
		char *response, size_t resp_size)
{
    pthread_mutex_lock(&store_mutex);

    if (strlen(msg->key) >= MAX_KEY_LEN)
    {
        pthread_mutex_unlock(&store_mutex);
        format_response(response, resp_size, RESP_ERROR, "Key too long");
        return -1;
    }
    if (strlen(msg->value) >= MAX_VALUE_LEN)
    {
        pthread_mutex_unlock(&store_mutex);
        format_response(response, resp_size, RESP_ERROR, "Value too long");
        return -1;
    }
    if (strlen(msg->owner_id) >= OWNER_ID_LEN)
    {
        pthread_mutex_unlock(&store_mutex);
        format_response(response, resp_size, RESP_ERROR, "OwnerID too long");
        return -1;
    }

    int existing = find_entry(msg->key);
    if (existing != -1)
    {
        pthread_mutex_unlock(&store_mutex);
        format_response(response, resp_size, RESP_EXISTS, "Key already exists");
        return -1;
    }
    int slot = find_free_slot();
    if (slot == -1)
    {
        pthread_mutex_unlock(&store_mutex);
        format_response(response, resp_size, RESP_FULL, "Store is full");
        return -1;
    }

    strncpy(kv_store[slot].key, msg->key, MAX_KEY_LEN - 1);
    kv_store[slot].key[MAX_KEY_LEN - 1] = '\0';

    strncpy(kv_store[slot].value, msg->value, MAX_VALUE_LEN - 1);
    kv_store[slot].value[MAX_VALUE_LEN - 1] = '\0';

    strncpy(kv_store[slot].owner_id, msg->owner_id, OWNER_ID_LEN - 1);
    kv_store[slot].owner_id[OWNER_ID_LEN - 1] = '\0';

    strncpy(kv_store[slot].owner_ip, client_info->client_ip, INET_ADDRSTRLEN - 1);
    kv_store[slot].owner_ip[INET_ADDRSTRLEN - 1] = '\0';

    kv_store[slot].owner_port = client_info->client_port;
    kv_store[slot].in_use = 1;

    printf("[DB LOG] Added key = '%s' by ip=%s port=%d owner id=%s\n",
        kv_store[slot].key, kv_store[slot].owner_ip, kv_store[slot].owner_port,
        kv_store[slot].owner_id);

    pthread_mutex_unlock(&store_mutex);

    format_response(response, resp_size, RESP_OK, "Added successfully");
    return 0;
}

int kv_get(const protocol_msg_t *msg, char *response, size_t resp_size)
{
    pthread_mutex_lock(&store_mutex);

    int index = find_entry(msg->key);
    if (index == -1)
    {
        pthread_mutex_unlock(&store_mutex);
        format_response(response, resp_size, RESP_NOTFOUND, "Key not found");
        return -1;
    }
    format_response(response, resp_size, RESP_OK, kv_store[index].value);

    pthread_mutex_unlock(&store_mutex);
    return 0;
}

int kv_delete(const protocol_msg_t *msg, client_info_t *client_info, 
		char *response, size_t resp_size)
{
    pthread_mutex_lock(&store_mutex);

    int index = find_entry(msg->key);
    if (index == -1)
    {
        pthread_mutex_unlock(&store_mutex);
        format_response(response, resp_size, RESP_NOTFOUND, "Key not found");
        return -1;
    }
    if (!check_ownership(index, msg->owner_id))
    {
        pthread_mutex_unlock(&store_mutex);
        format_response(response, resp_size, RESP_DENIED, "Permission denied");
        return -1;
    }

    printf("[DB LOG] Deleted key='%s' by ip=%s port=%d owner id=%s\n",
        kv_store[index].key, client_info->client_ip, client_info->client_port,
        msg->owner_id);

    memset(&kv_store[index], 0, sizeof(kvp_entry_t));
    kv_store[index].in_use = 0;

    pthread_mutex_unlock(&store_mutex);

    format_response(response, resp_size, RESP_OK, "Deleted successfully");
    return 0;
}

int kv_modify(const protocol_msg_t *msg, client_info_t *client_info, 
		char *response, size_t resp_size)
{
    pthread_mutex_lock(&store_mutex);

    if (strlen(msg->value) >= MAX_VALUE_LEN)
    {
        pthread_mutex_unlock(&store_mutex);
        format_response(response, resp_size, RESP_ERROR, "Value too long");
        return -1;
    }
    int index = find_entry(msg->key);
    if (index == -1)
    {
        pthread_mutex_unlock(&store_mutex);
        format_response(response, resp_size, RESP_NOTFOUND, "Key not found");
        return -1;
    }
    if (!check_ownership(index, msg->owner_id))
    {
        pthread_mutex_unlock(&store_mutex);
        format_response(response, resp_size, RESP_DENIED, "Permission denied");
        return -1;
    }
    strncpy(kv_store[index].value, msg->value, MAX_VALUE_LEN - 1);
    kv_store[index].value[MAX_VALUE_LEN - 1] = '\0';

    printf("[DB LOG] Modified key='%s' by ip=%s port=%d owner id=%s\n",
        kv_store[index].key, client_info->client_ip, client_info->client_port, 
	msg->owner_id);

    pthread_mutex_unlock(&store_mutex);

    format_response(response, resp_size, RESP_OK, "Modified successfully");
    return 0;
}

int kv_list(char *response, size_t resp_size)
{
    char temp[BUFFER_SIZE] = {0};
    int count = 0;

    pthread_mutex_lock(&store_mutex);

    for (int i = 0; i < MAX_ENTRIES; i++)
    {
        if (kv_store[i].in_use)
        {
            if (count > 0)
            {
                strncat(temp, ",", BUFFER_SIZE - strlen(temp) - 1);
            }
            strncat(temp, kv_store[i].key, BUFFER_SIZE - strlen(temp) - 1);
            count++;
        }
    }

    pthread_mutex_unlock(&store_mutex);

    if (count == 0)
    {
        format_response(response, resp_size, RESP_OK, "No keys stored");
    }
    else
    {
        char msg[BUFFER_SIZE];
	//make sure not to exceed msg size
        snprintf(msg, BUFFER_SIZE, "%d keys: ", count);

	//find how much space is left
	size_t msg_len = strlen(msg);
	size_t avail = BUFFER_SIZE - msg_len - 1;

	//truncate temp if neccessary by copying only up to, avail bytes
	strncat(msg, temp, avail);
	msg[BUFFER_SIZE - 1] = '\0';

        format_response(response, resp_size, RESP_OK, msg);
    }
    return 0;
}
