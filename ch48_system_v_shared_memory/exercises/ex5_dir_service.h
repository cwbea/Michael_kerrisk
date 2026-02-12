#ifndef EX5_DIR_SERVICE_H
#define EX5_DIR_SERVICE_H

#include <sys/types.h>

#define DS_SHM_KEY 0x1234
#define DS_SEM_KEY 0x5678

#define DS_MAX_ENTRIES 256
#define DS_NAME_LEN 64
#define DS_VALUE_LEN 256

//each entry in shared memory
typedef struct 
{
	int in_use;            //0 = free, 1 = occupied
	char name[DS_NAME_LEN];
	char value[DS_VALUE_LEN];
} ds_entry_t;

//shared memory region header
typedef struct
{
	int num_entries;
	ds_entry_t entries[DS_MAX_ENTRIES];
} ds_shm_t;

//opaque handle returned by ds_open()
typedef struct
{
	int shmid;
	int semid;
	ds_shm_t *shm;    //pointer mapped into process
} ds_handle_t;


//public API
//All update operations lock semaphore for exclusive access

//lifecycle
int ds_create(ds_handle_t *h);
int ds_open(ds_handle_t *h);
int ds_close(ds_handle_t *h);
int ds_remove(ds_handle_t *h);

//operations (return 0 on success, -1 on error)
int ds_add(ds_handle_t *h, const char *name, const char *value);
int ds_update(ds_handle_t *h, const char *name, const char *value);
int ds_delete(ds_handle_t *h, const char *name);
int ds_get(ds_handle_t *h, const char *name, char *out_value, size_t out_size);

#endif
