#include <stdio.h>
#include <sys/ipc.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/sysmacros.h>

int main()
{
	struct stat file_info;
	const char *filename = "testfile";
	int proj_id = 65;
	key_t key;

	//ensure file exists
	FILE *fp  = fopen(filename, "w");
	if (fp == NULL)
	{
		perror("fopen");
		exit(EXIT_FAILURE);
	}

	fclose(fp);

	//get file metadata
	if (stat(filename, &file_info) == -1)
	{
		perror("stat");
		exit(EXIT_FAILURE);
	}
	
	//extract the minor device number from the device ID
	//int minor_dev = minor(file_info.st_dev);

	//generate IPC key with ftok
	key = ftok(filename, proj_id);
	if (key == -1)
	{
		perror("ftok");
		exit(EXIT_FAILURE);
	}
	
	//show values
	printf("File: %s\n", filename);
	printf("i-node number: 0x%lx\n", (unsigned long)file_info.st_ino);
	printf("proj_id: 0x%x\n", proj_id);
	printf("ftok() key: 0x%lx\n", (unsigned long)key);

	exit(EXIT_SUCCESS);
}
	


