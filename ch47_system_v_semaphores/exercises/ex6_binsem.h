#ifndef EX6_BINSEM_H
#define EX6_BINSEM_H

#include <sys/types.h>

int binsem_init(const char *fifo_path, int initial_value);

int binsem_reserve(const char *fifo_path);

int binsem_tryreserve(const char *fifo_path);

int binsem_release(const char *fifo_path);

int binsem_destroy(const char *fifo_path);

#endif
