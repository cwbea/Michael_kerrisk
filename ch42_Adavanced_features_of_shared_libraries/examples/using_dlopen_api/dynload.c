#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

static void usage(const char *prog)
{
	fprintf(stderr, "Usage: %s lib-path func-name\n", prog);
	exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
	void *libHandle;
	void (*funcp)(void) = NULL;
	const char *err;
		
	if (argc != 3 || strcmp(argv[1], "--help") == 0)
		usage(argv[0]);

	//load shared library
	libHandle = dlopen(argv[1], RTLD_LAZY);
	if (libHandle == NULL)
	{
		fprintf(stderr, "dlopen: %s\n", dlerror());
		exit(EXIT_FAILURE);
	}

	dlerror();

	*(void**)(&funcp) = dlsym(libHandle, argv[2]);

	if ((err = dlerror()) != NULL)
	{
		fprintf(stderr, "dlsym: %s\n", err);
		dlclose(libHandle);
		exit(EXIT_FAILURE);
	}

	if (funcp == NULL)
	{
		fprintf(stderr, "%s: symbol resolved to NULL\n", argv[2]);
	}
	else
	{
		(*funcp)();
	}

	dlclose(libHandle);
	return EXIT_SUCCESS;
}


