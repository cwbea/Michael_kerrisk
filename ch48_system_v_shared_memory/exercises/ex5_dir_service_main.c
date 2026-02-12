#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "ex5_dir_service.h"

int main()
{
	ds_handle_t dir;
	int created = 1;

	//create shared directory service
	if (ds_create(&dir) == -1)
	{

		printf("Directory already exists, opening existing one...\n");
		created = 0;
		if (ds_open(&dir) == -1)
		{
			perror("ds_open");
			return -1;
		}
	}

	//add entries
	ds_add(&dir, "name1", "value1");
	ds_add(&dir, "name2", "value2");

	//get and print entry
	char buf[64];
	if (ds_get(&dir, "name1", buf, sizeof(buf)) == 0)
		printf("name1 -> %s\n", buf);

	//update entry
	ds_update(&dir, "name1", "new_value1");
	ds_get(&dir, "name1", buf, sizeof(buf));
	printf("After update: name1 -> %s\n", buf);
	
	//delete entry
	ds_delete(&dir, "name2");
	if (ds_get(&dir, "name2", buf, sizeof(buf)) == -1)
		printf("name2 successfully deleted\n");


	//resource order
	//remove shared memory and semaphore
	if (created)
	{
		if (ds_remove(&dir) == 0)
		printf("Directory service removed successfully\n");
		else
		printf("Failed to remove directory service\n");
	}
	else
	{
		ds_close(&dir);
		printf("Opened existing directory, not removing.\n");
	}

	exit(EXIT_SUCCESS);
}

