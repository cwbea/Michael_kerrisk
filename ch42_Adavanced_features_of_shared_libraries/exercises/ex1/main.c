#include <stdio.h>
#include <dlfcn.h>
#include <stdlib.h>

int main(void)
{
	void *handleA, *handleB;
	void (*bar)(void);

	//load libA first
	handleA = dlopen("./libA.so", RTLD_LAZY);
	if (!handleA)
	{
		fprintf(stderr, "Failed to load libA: %s\n", dlerror());
		exit(1);
	}

	//load libB which depends on libA
	handleB = dlopen("./libB.so", RTLD_LAZY);
	if (!handleB)
	{
		fprintf(stderr, "Failed to load libB: %s\n", dlerror());
		exit(1);
	}

	//resolve bar() from libB
	bar = dlsym(handleB, "bar");
	if (!bar)
	{
		fprintf(stderr, "Failed to find bar(): %s\n", dlerror());
		exit(1);
	}

	bar();

	//close libA
	printf("Closing libA...\n");
	dlclose(handleA);

	//call bar() again - libA should still work
	printf("Calling bar() after dlclose(libA):\n");
	bar();

	//finally close libB
	dlclose(handleB);
	exit(EXIT_SUCCESS);
}
