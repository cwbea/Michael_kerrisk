#ifndef EX4_KV_UTILS_H
#define EX4_KV_UTILS_H

#include "ex4_kv_proto.h"
#include <stddef.h>

void generate_owner_id(char *dest, size_t len);
void init_kv_store();
int find_entry(const char *key);
int find_free_slot();
int check_ownership(int entry_index, const char *owner_id);
int parse_message(const char *buffer, protocol_msg_t *msg);
int format_response(char *buffer, size_t buf_size, const char *status, const char *message);

extern kvp_entry_t kv_store[MAX_ENTRIES];

#endif
