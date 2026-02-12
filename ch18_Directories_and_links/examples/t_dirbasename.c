#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libgen.h>


int main(int argc, char *argv[])
{
	char *t1, *t2;
	int j;

	for (j = 1; j < argc; j++)
	{
		t1 = strdup(argv[j]);
		if (t1 == NULL)
		{
			perror("strdup");
			exit(EXIT_FAILURE);
		}

		t2 = strdup(argv[j]);
		if (t2 == NULL)
		{
			perror("strdup");
			free(t1);
			exit(EXIT_FAILURE);
		}

		printf("%s ==> %s + %s\n", argv[j], dirname(t1), basename(t2));

		free(t1);
		free(t2);
	}


	exit(EXIT_SUCCESS);
}
