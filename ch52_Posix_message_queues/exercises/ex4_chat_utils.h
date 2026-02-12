#ifndef EX4_CHAT_UTILS_H
#define EX4_CHAT_UTILS_H

#include "ex4_chat_common.h"

void fatal_error(const char *msg);
void print_warning(const char *msg);
mqd_t create_queue(const char *username);
mqd_t open_queue(const char *username);
void cleanup_queue(mqd_t queue_desc, const char *username);
void build_queue_name(const char *username, char *queue_name, size_t size);
int send_message(mqd_t queue, const char *sender_name, const char *text);
int stdin_has_input(void);
int receive_message(mqd_t queue, chat_message_t *msg);
void display_message(const chat_message_t *msg);

#endif
