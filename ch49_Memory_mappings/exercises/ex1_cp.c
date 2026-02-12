#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s <source> <destination>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	//open source file
	int src_fd = open(argv[1], O_RDONLY);
	if (src_fd == -1)
	{
		perror("open source");
		exit(EXIT_FAILURE);
	}

	//get source file info
	struct stat src_stat;
	if (fstat(src_fd, &src_stat) == -1)
	{
		perror("fstat");
		close(src_fd);
		exit(EXIT_FAILURE);
	}

	//size of source file
	off_t file_size = src_stat.st_size;

	//open destination file 
	int dst_fd = open(argv[2], O_RDWR | O_CREAT | O_TRUNC, 0666);
	if (dst_fd == -1)
	{
		perror("open destination");
		close(src_fd);
		exit(EXIT_FAILURE);
	}

	//set the destination file size to match source file
	if (ftruncate(dst_fd, file_size) == -1)
	{
		perror("ftruncate");
		close(src_fd);
		close(dst_fd);
		exit(EXIT_FAILURE);
	}

	//map source file into memory (read-only)
	char *src_map = mmap(NULL, file_size, PROT_READ, MAP_SHARED, src_fd, 0);
	if (src_map == MAP_FAILED)
	{
		perror("mmap source");
		close(src_fd);
		close(dst_fd);
		exit(EXIT_FAILURE);
	}

	//map destination file into memory (read/write)
	char *dst_map = mmap(NULL, file_size, 
			     PROT_READ | PROT_WRITE, MAP_SHARED, dst_fd, 0);
	if (dst_map == MAP_FAILED)
	{
		perror("mmap destination");
		munmap(src_map, file_size);
		close(src_fd);
		close(dst_fd);
		exit(EXIT_FAILURE);
	}
	
	//copy data from source mapping to destination mapping
	memcpy(dst_map, src_map, file_size);

	//unmap source and destination mappings
	if (munmap(src_map, file_size) == -1)
	{
		perror("munmap source");
	}

	if (munmap(dst_map, file_size) == -1)
	{
		perror("munmap destination");
	}

	//close file descriptors
	close(src_fd);
	close(dst_fd);

	printf("File copied sucessfully using mmap and memcpy\n");

	exit(EXIT_SUCCESS);
}


	
	
	







