#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <linux/capability.h>
#include <sys/capability.h>

int main(void)
{
	FILE *fp;
	char line[256];

	fp = fopen("/proc/self/status", "r");
	if (!fp)
	{
		perror("fopen");
		return 1;
	}

	unsigned long long capbnd = 0;

	while (fgets(line, sizeof(line), fp))
	{
		if (strncmp(line, "CapBnd:", 7) == 0)
		{
			//extract the hex value after "CapBnd"
			sscanf(line + 7, "%llx", &capbnd);
			break;
		}
	}

	fclose(fp);

	printf("CapBnd (hex): %016llx\n", capbnd);
	printf("Capabilities in bounding set:\n");

	//check each possible compatibility bit (0-63)
	for (int cap = 0; cap <= 63; cap++)
	{
		if (capbnd & (1ULL << cap))
		{
			const char *name = cap_to_name(cap);
			if (name)
				printf("  %-2d %s\n", cap, name);
			else
				printf("  %-2d (unknown)\n", cap);
		}
	}

	return 0;
}
