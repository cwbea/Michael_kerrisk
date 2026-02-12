#include <stdio.h>
#include <utmpx.h>
#include <time.h>
#include <stdlib.h>

int main(void)
{
	struct utmpx *entry;

	setutxent();
	
	while ((entry = getutxent()) != NULL)
	{
		if (entry->ut_type == USER_PROCESS)
		{
			printf("%-10s %-8s %-24.24s %s", entry->ut_user, entry->ut_line,
						ctime((time_t *)&entry->ut_tv.tv_sec),
						entry->ut_host);
		}
	}
	
	endutxent();
	
	exit(EXIT_SUCCESS);
}
