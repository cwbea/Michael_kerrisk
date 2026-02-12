#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <stdbool.h>
#include <signal.h>

#define POPEN_FMT "/bin/ls -d %s 2> /dev/null"
#define PAT_SIZE 50
#define PCMD_BUF_SIZE (sizeof(POPEN_FMT) + PAT_SIZE)

int main(void)
{
	char pat[PAT_SIZE];
	char popenCmd[PCMD_BUF_SIZE];
	char pathname[PATH_MAX];
	bool badPattern;
	int len, fileCnt, j;
	FILE *fp;

	//read user pattern
	for (;;)
	{
		printf("pattern: ");
		fflush(stdout);

		if (fgets(pat, PAT_SIZE, stdin) == NULL) //ctrl + D
			break;

		len = strlen(pat);
		if (len <= 1)  //Enter
			continue;

		if (pat[len - 1] == '\n') //remove newline
			pat[len - 1] = '\0';

		//validate pattern for safe characters
		badPattern = false;

		for (j = 0; j < len && !badPattern; j++)
		{
			if (!isalnum((unsigned char)pat[j]) &&
			    strchr("_*?[^-].", pat[j]) == NULL)
			{
				badPattern = true;
			}
		}

		if (badPattern)
		{
			printf("Bad pattern character: %c\n", pat[j - 1]);
			continue; //ask for another pattern
		}

		//build command: sub pattern into ls fmt
		snprintf(popenCmd, PCMD_BUF_SIZE, POPEN_FMT, pat);
		popenCmd[PCMD_BUF_SIZE - 1] = '\0';

		//open a process to execute the command and read its output
		fp = popen(popenCmd, "r");
		if (fp == NULL)
		{
			perror("popen failed");
			continue;
		}

		//read the command's output
		fileCnt = 0; //counter for matching files

		while (fgets(pathname, PATH_MAX, fp) != NULL)
		{
			printf("%s", pathname);
			fileCnt++;
		}

		//close pipe and report results
		int status = pclose(fp);

		printf("%d matching file%s\n", fileCnt, (fileCnt != 1) ? "s" : "");
		printf("pclose() status == %#x\n", (unsigned int) status);
	}

	exit(EXIT_SUCCESS);
}

		



		
					





		

