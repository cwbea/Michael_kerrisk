#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

static void usage(const char *progname)
{
	fprintf(stderr, "Usage: %s lib-path func-name\n", progname);
	exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
	if (argc != 3 || strcmp(argv[1], "--help") == 0)
		usage(argv[0]);

	//open the shared library
	void *libHandle = dlopen(argv[1], RTLD_LAZY);
	if (libHandle == NULL)
	{
		fprintf(stderr, "dlopen(%s) failed: %s\n", argv[1], dlerror());
		exit(EXIT_FAILURE);
	}

	//look up a symbol (function) using dlsym()
	void (*funcp)(void);
	dlerror();
	*(void **) (&funcp) = dlsym(libHandle, argv[2]);

	const char *err = dlerror();
	if (err != NULL)
	{
		fprintf(stderr, "dlsym error: %s\n", err);
		dlclose(libHandle);
		exit(EXIT_FAILURE);
	}

	//call the function returned by dlsym()
	if (funcp == NULL)
	{
		printf("%s is NULL\n", argv[2]);
	}
	else
	{
		(*funcp)();
	}

	//add dladdr() to get symbol info
	Dl_info info;
	if (dladdr((void *)funcp, &info) != 0)
	{
		printf("\n===== dladdr() info ====\n");
		printf("Shared object: %s\n", info.dli_fname);
		printf("Base address :  %p\n", info.dli_fbase);
		printf("Symbol name  :  %s\n", info.dli_sname);
		printf("Symbol addr  :  %p\n", info.dli_saddr);
	}
	else
	{
		fprintf(stderr, "dladdr() failed\n");
	}

	//close library handle
	dlclose(libHandle);
	return 0;
}

