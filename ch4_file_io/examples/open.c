#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include "error_functions.h"
#include "hdr.h"

int main(void)
{
	int fd;

	fd = open("startup", O_RDONLY);
	if (fd == -1)
		errExit("open startup");
	close(fd);

	fd = open("myfile", O_RDWR | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
	if (fd == -1)
		errExit("open myfile");
	close(fd);

	fd = open("w.log", O_WRONLY | O_CREAT | O_APPEND, S_IRUSR | S_IWUSR);
	if (fd == -1)
		errExit("open w.log");
	close(fd);

	return 0;
}


