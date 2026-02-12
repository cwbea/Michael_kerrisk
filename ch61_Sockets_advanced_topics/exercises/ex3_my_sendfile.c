#include <sys/types.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 8192

ssize_t my_sendfile(int out_fd, int in_fd, off_t *offset, size_t count)
{
	char buffer[BUFFER_SIZE];
	ssize_t bytes_written;
	ssize_t bytes_read;
	ssize_t total_sent = 0;
	size_t to_read;
	off_t original_pos = 0;

	//if caller provided an offset, first save current file pos so we can
	//restore it later and then seek to the caller specified offset pos
	if (offset != NULL)
	{
		original_pos = lseek(in_fd, 0, SEEK_CUR);
		if (original_pos == (off_t)-1)
		{
			return -1;
		}

		if (lseek(in_fd, *offset, SEEK_SET) == (off_t)-1)
		{
			return -1;
		}
	}

	while (count > 0)
	{
		//prevent reading more than requested
		to_read = (count < BUFFER_SIZE) ? count : BUFFER_SIZE;

		bytes_read = read(in_fd, buffer, to_read);
		if (bytes_read == -1)
		{
			if (errno == EINTR)
			{
				continue;
			}

			if (total_sent > 0)
			{
				break;
			}

			return -1;
		}

		if (bytes_read == 0)
		{
			break;
		}

		ssize_t write_offset = 0;

		while (write_offset < bytes_read)
		{
			bytes_written = write(out_fd, buffer + write_offset, 
					bytes_read - write_offset);

			if (bytes_written == -1)
			{
				if (errno == EINTR)
				{
					continue;
				}

				if (total_sent > 0)
				{
					goto done; 
				}

				return -1;
			}

			write_offset += bytes_written;
			total_sent += bytes_written;
		}

		count -= bytes_read;
	}

done:
	if (offset != NULL)
	{
		*offset = *offset + total_sent;

		lseek(in_fd, original_pos, SEEK_SET);
	}

	return total_sent;
}

		
		

