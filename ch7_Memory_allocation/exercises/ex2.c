#include <unistd.h>
#include <string.h>
#include <stdio.h>

typedef struct Block
{
	size_t size;
	int free;
	struct Block *next;
} Block;

#define BLOCK_SIZE sizeof(Block)

static Block *freeList = NULL;

Block *find_free_block(size_t size)
{
	Block *curr = freeList;
	while (curr)
	{
		if (curr->free && curr->size >= size)
		{
			return curr;
		}
		
		curr = curr->next;
	}

	return NULL;
}

Block *request_space(Block *last, size_t size)
{
	Block *block = sbrk(0);
	void *request = sbrk(size + BLOCK_SIZE);
	if (request == (void*) -1)
	{
		return NULL;
	}

	block->size = size;
	block->free = 0;
	block->next = NULL;

	if (last)
	{
		last->next = block;
	}

	return block;
}

void *my_malloc(size_t size)
{
	if (size <= 0)
		return NULL;

	Block *block;

	if (!freeList)
	{
		block = request_space(NULL, size);
		if (!block)
			return NULL;
		freeList =  block;
	}
	else
	{
		Block *last = freeList;
		block = find_free_block(size);
		if (!block)
		{
			while (last->next)
				last = last->next;
			block = request_space(last, size);
			if (!block)
				return NULL;
		}
		else
		{
			block->free = 0;
		}
	}

	return (block + 1);
}


void my_free(void *ptr)
{
	if (!ptr)
		return;

	Block *block = (Block *)ptr - 1;
	block->free = 1;
}


int main()
{
	printf("Program break at start: %p\n", sbrk(0));

	char *p = (char *) my_malloc(20);
	printf("Allocated 20 bytes at %p\n", p);

	char *q = (char*) my_malloc(50);
	printf("Allocated 50 bytes at  %p\n", (void *)q);

	my_free(p);
	printf("Freed 20 bytes\n");

	char *r = (char *) my_malloc(10);
	printf("Allocated 10 bytes (reused freed block) at %p\n", r);

	printf("Program break at end: %p\n", sbrk(0));
}


