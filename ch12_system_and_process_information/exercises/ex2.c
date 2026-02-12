#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <ctype.h>
#include <unistd.h>
#include <errno.h>
#include <limits.h>

typedef struct Process
{
	int pid;
	int ppid;
	char name[256];
	struct Process *next;
} Process;

Process *read_process_info(const char *pid_str)
{
	char *endptr = NULL;
	long pid_long = strtol(pid_str, &endptr, 10);

	if (endptr == pid_str || *endptr != '\0')
		return NULL;

	if (pid_long > INT_MAX || pid_long < 0)
		return NULL;

	int pid = (int)pid_long;

	char path[64];
	int n = snprintf(path, sizeof(path), "/proc/%s/status", pid_str);

	if (n < 0 || n >= (int)sizeof(path))
	{
		return NULL;
	}

	FILE *fp = fopen(path, "r");
	if (!fp)
	{
		return NULL;
	}

	int ppid = -1;
	char name_buf[256];
	name_buf[0] = '\0';

	char line[1024];

	while (fgets(line, sizeof(line), fp))
	{
		if (strncmp(line, "Name:", 5) == 0)
		{
			char tmp[256];
			if (sscanf(line, "Name:%255s", tmp) == 1)
			{
				strncpy(name_buf, tmp, sizeof(name_buf));
				name_buf[sizeof(name_buf) - 1] = '\0';
			}

			continue;
		}

		if (strncmp(line, "PPid:", 5) == 0)
		{
			int tmp_ppid;
			if (sscanf(line, "PPid:%d", &tmp_ppid) == 1)
			{
				ppid = tmp_ppid;
			}
			continue;
		}

		if (name_buf[0] != '\0' && ppid != -1)
		{
			break;
		}
	}

	fclose(fp);

	if (name_buf[0] == '\0')
	{
		strncpy(name_buf, "?", sizeof(name_buf));
		name_buf[sizeof(name_buf) - 1] = '\0';
	}

	if (ppid == -1)
	{
	
		ppid = 0;
	}

	Process *node = (Process *)malloc(sizeof(Process));
	if (!node)
	{
		return NULL;
	}

	node->pid = pid;
	node->ppid = ppid;
	strncpy(node->name, name_buf, sizeof(node->name));
	node->name[sizeof(node->name) - 1] = '\0';
	node->next = NULL;

	return node;
}


Process *read_all_processes(void)
{
	DIR *dirp;
	struct dirent *entry;
	Process *head = NULL;
	Process *tail = NULL;

	dirp = opendir("/proc");
	if (!dirp)
	{
		perror("opendir /proc");
		return NULL;
	}

	while ((entry = readdir(dirp)) != NULL)
	{
		int is_number = 1;
		for (const char *p = entry->d_name; *p; p++)
		{
			if (!isdigit((unsigned char)*p))
			{
				is_number = 0;
				break;
			}
		}

		if (!is_number)
		{
			continue;
		}

		Process *node = read_process_info(entry->d_name);
		if (!node)
		{
			continue;
		}

		if (head == NULL)
		{
			head = node;
			tail = node;
		}
		else
		{
			tail->next = node;
			tail = node;
		}
	}

	closedir(dirp);

	return head;
}


void print_tree(Process *head, int parent_id, int level)
{
	Process *current = head;

	while (current != NULL)
	{
		if (current->ppid == parent_id)
		{
			for (int i = 0; i < level; i++)
			{
				printf(" ");
			}

			printf("%s(%d)\n", current->name, current->ppid);

			print_tree(head, current->pid, level + 1);
		}

		current = current->next;
	}
}


int main(void)
{
	Process *head = read_all_processes();

	if (head == NULL)
	{
		fprintf(stderr, "No processes found or failed to read /proc\n");
		return EXIT_FAILURE;
	}

	print_tree(head, 1, 0);

	Process *current = head;
	while (current != NULL)
	{
		Process *next = current->next;
		free(current);
		current = next;
	}

	return EXIT_SUCCESS;
}

