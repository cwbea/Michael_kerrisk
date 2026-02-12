#include "ex5_dir_service.h"
#include <sys/shm.h>
#include <sys/sem.h>
#include <string.h>
#include <stdio.h>

//- - - - - - - - - - - - -semaphore helpers (private)- - - - - - - -
static int lock_sem(int semid)
{
	struct sembuf sop = {0, -1, 0};
	if (semop(semid, &sop, 1) == -1)
		return -1;
	return 0;
}

static int unlock_sem(int semid)
{
	struct sembuf op = {0, +1, 0};
	if (semop(semid, &op, 1) == -1)
		return -1;
	return 0;
}

//- - - - - - - - - - - public API: create/open/close - - - - - - - -

int ds_create(ds_handle_t *h)
{
	//create shared memory
	int shmid = shmget(DS_SHM_KEY, sizeof(ds_shm_t), IPC_CREAT | IPC_EXCL | 0666);	     	      if (shmid == -1)
		return -1;

	//create 1 semaphore
	int semid = semget(DS_SEM_KEY, 1, IPC_CREAT | IPC_EXCL | 0666);
	if (semid == -1)
	{
		shmctl(shmid, IPC_RMID, NULL); //cleanup shared memory
		return -1;
	}

	//initialize semaphore to 1 (unlocked)
	if (semctl(semid, 0, SETVAL, 1) == -1)
	{
		semctl(semid, 0, IPC_RMID, 0); //cleanup sem
		shmctl(shmid, IPC_RMID, NULL); //cleanup shm
		return -1;
	}

	//attach shared memory
	ds_shm_t *shm = shmat(shmid, NULL, 0);
	if (shm == (void*) -1) 
	{
		semctl(semid, 0, IPC_RMID, 0); //cleanup sem
		shmctl(shmid, IPC_RMID, NULL); //cleanup shm
		return -1;
	}

	//initialize directory
	shm->num_entries = 0;
	memset(shm->entries, 0, sizeof(shm->entries));

	//populate handle
	h->shmid = shmid;
	h->semid = semid;
	h->shm = shm;

	return 0;
}


int ds_open(ds_handle_t *h)
{
	int shmid = shmget(DS_SHM_KEY, sizeof(ds_shm_t), 0666);
	if (shmid == -1)
		return -1;

	int semid = semget(DS_SEM_KEY, 1, 0666);
	if (semid == -1)
		return -1;

	ds_shm_t *shm = shmat(shmid, NULL, 0);
	if (shm == (void *) -1)
		return -1;

	h->shmid = shmid;
	h->semid = semid;
	h->shm = shm;

	return 0;
}


int ds_close(ds_handle_t *h)
{
	if (h->shm)
		shmdt(h->shm);

	h->shmid = -1;
	h->semid = -1;
	h->shm = NULL;

	return 0;
}

int ds_remove(ds_handle_t *h)
{
	if (!h)
		return -1;

	if (h->shm)
		shmdt(h->shm);

	if (shmctl(h->shmid, IPC_RMID, NULL) == -1)
		return -1;

	if (semctl(h->semid, 0, IPC_RMID) == -1)
		return -1;

	h->shmid = -1;
	h->semid = -1;
	h->shm = NULL;

	return 0;
}




//- - - -  - - - - - - - -Operations-- - - - - - - - -  - - - -

int ds_add(ds_handle_t *h, const char *name, const char *value)
{
	//simple sanity check
	if (!h || !name || !value)
		return -1;

	//lock sem to ensure exclusive access
	if (lock_sem(h->semid) == -1)
		return -1;

	//check if directory is full
	if (h->shm->num_entries >= DS_MAX_ENTRIES)
	{
		unlock_sem(h->semid);
		return -1;
	}

	//check if name already exists
	for (int i = 0; i < DS_MAX_ENTRIES; i++)
	{
		if (h->shm->entries[i].in_use && 
		   strcmp(h->shm->entries[i].name, name) == 0)
		{
			unlock_sem(h->semid);
			return -1;
		}
	}


	int added = 0;
	for (int i = 0; i < DS_MAX_ENTRIES; i++)
	{
		//first find free slot
		if (!h->shm->entries[i].in_use)
		{
			h->shm->entries[i].in_use = 1;
			strncpy(h->shm->entries[i].name, name, DS_NAME_LEN-1);
			h->shm->entries[i].name[DS_NAME_LEN-1] = '\0';
			strncpy(h->shm->entries[i].value, value, DS_VALUE_LEN-1);
			h->shm->entries[i].value[DS_VALUE_LEN - 1] = '\0';
			h->shm->num_entries++;
			added = 1;
			break;
		}
	}

	unlock_sem(h->semid); //release exclusive access
	return added ? 0 : -1;
}
		
int ds_get(ds_handle_t *h, const char *name, char *out_value, size_t out_size)
{
	//sanity check
	if (!h || !name || !out_value || out_size == 0)
		return -1;

	//lock sem to ensure consistent read
	if (lock_sem(h->semid) == -1)
		return -1;

	int found = 0;
	for (int i = 0; i < DS_MAX_ENTRIES; i++)
	{
		if (h->shm->entries[i].in_use && strcmp(h->shm->entries[i].name, name) == 0)
		{
			//copy value safely to user buffer
			strncpy(out_value, h->shm->entries[i].value, out_size - 1);
			out_value[out_size - 1] = '\0';
			found = 1;
			break;
		}
	}
	
	unlock_sem(h->semid);
	
	return found ? 0 : -1;
}


//update value of an existing entry
int ds_update(ds_handle_t *h, const char *name, const char *new_value)
{
	if (!h || !name || !new_value)
		return -1;

	//lock semaphore to ensure exclusive access
	if (lock_sem(h->semid) == -1)
		return -1;

	int updated = 0;

	for (int i = 0; i < DS_MAX_ENTRIES; i++)
	{
		if (h->shm->entries[i].in_use && strcmp(h->shm->entries[i].name, name) == 0)
		{
			//update value safely
			strncpy(h->shm->entries[i].value, new_value, DS_VALUE_LEN - 1);
			h->shm->entries[i].value[DS_VALUE_LEN - 1] = '\0';
			updated = 1;
			break;
		}
	}

	//unlock semaphore after operation
	unlock_sem(h->semid);

	return updated ? 0 : -1;
}


int ds_delete(ds_handle_t *h, const char *name)
{
	if (!h || !name)
		return -1;

	//lock semaphore to ensure exclusive access
	if (lock_sem(h->semid) == -1)
		return -1;

	int deleted = 0;
	for (int i = 0; i < DS_MAX_ENTRIES; i++)
	{
		if (h->shm->entries[i].in_use && strcmp(h->shm->entries[i].name, name) == 0)
		{
			//mark entry as unused
			h->shm->entries[i].in_use = 0;
			//optional: clear name and value for cleanliness
			h->shm->entries[i].name[0] = '\0';
			h->shm->entries[i].value[0] = '\0';
			h->shm->num_entries--;
			deleted = 1;
			break;
		}
	}

	unlock_sem(h->semid);

	return deleted ? 0 : -1;
}

//optional debug: list all entries
void ds_list(ds_handle_t *h)
{
	if (!h || !h->shm)
		return;

	if (lock_sem(h->semid) == -1)
		return;

	printf("Directory entries (%d):\n", h->shm->num_entries);
	for (int i = 0; i < DS_MAX_ENTRIES; i++)
	{
		if (h->shm->entries[i].in_use)
		{
			printf("  %s = %s\n", h->shm->entries[i].name, 
					      h->shm->entries[i].value);
		}
	}

	unlock_sem(h->semid);
}
