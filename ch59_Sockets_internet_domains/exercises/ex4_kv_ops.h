#ifndef EX4_KV_OPS_H
#define EX4_KV_OPS_H

#include "ex4_kv_proto.h"

int kv_add(const protocol_msg_t *msg, client_info_t *client_info, 
		char *response, size_t resp_size);

int kv_get(const protocol_msg_t *msg, char *response, size_t resp_size);

int kv_delete(const protocol_msg_t *msg, client_info_t *client_info,
	       	char *response, size_t resp_size);

int kv_modify(const protocol_msg_t *msg, client_info_t *client_info, 
		char *response, size_t resp_size);

int kv_list(char *response, size_t resp_size);

#endif
