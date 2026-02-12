/*Program worked on my system just fine*/

#include <stdio.h>
#include <setjmp.h>
#include <stdlib.h>

jmp_buf env;

void unpredictableFunction()
{
	int localVar = 42;
	printf("Inside unpredictable function: localVar = %d\n", localVar);
}

int main()
{
	int val;

	val = setjmp(env);
	if (val == 0)
	{
		printf("First time through, calling unpredictableFunction()\n");
		unpredictableFunction();
		printf("After unpredictableFunction returned, trying longjmp()\n");
		longjmp(env, 1);
	}
	else
	{
		printf("After longjump, val = %d\n", val);
	}

	printf("Program finished\n");
	return 0;
}
