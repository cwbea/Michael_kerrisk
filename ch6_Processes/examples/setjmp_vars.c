#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>

static jmp_buf env;

static void dojmp(int nvar, int rvar, int vvar)
{
	printf("Inside dojump(): nvar=%d rvar=%d vvar=%d\n", nvar, rvar, vvar);
	longjmp(env, 1);
}

int main(void)
{
	int nvar;
	register int rvar; //register used for demo otherwise remove
	volatile int vvar;

	nvar = 111;
	rvar = 222;
	vvar = 333;

	if (setjmp(env) == 0)
	{
		nvar = 777;
		rvar = 888;
		vvar = 999;

		dojmp(nvar, rvar, vvar);
	}
	else
	{
		printf("After longjmp(): nvar=%d rvar=%d vvar=%d\n", nvar, rvar, vvar);
	}

	exit(EXIT_SUCCESS);
}
