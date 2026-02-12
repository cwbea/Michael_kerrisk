/*Why the executable is small (~16 KB)

Modern executables use different segments to store data:

Segment	    Contents	                    Size on Disk
.text	Program code (functions)	       Small (~KB)
.data	Initialized global/static variables	Size of initialized data
.bss	Uninitialized global/static variables	0 bytes on disk

mbuf is in .bss, the uninitialized data segment.

.bss does not occupy space in the executable file.

The OS will reserve memory for it when the program runs, 
filling it with zeros at runtime.

That’s why your executable is only 16 KB, even though mbuf is 10 MB.
The file on disk only stores code and initialized data. */



#include <stdio.h>
#include <stdlib.h>

char globBuf[65536];  /* Uninitialized data segment */
int primes[] = { 2, 3, 5, 7 };  /* Initialized data segment */

static int
square(int x)
{
    int result;  /* Allocated in frame for square() */
    result = x * x;  /* Calculating square */
    return result;  /* Return value passed via register */
    /* Uninitialized data segment */
    /* Initialized data segment */
    /* Allocated in frame for square() */
    /* Allocated in frame for square() */
    /* Return value passed via register */
}

static void
doCalc(int val)  /* Allocated in frame for doCalc() */
{
    printf("The square of %d is %d\n", val, square(val));

    if (val < 1000) {
        int t;  /* Allocated in frame for doCalc() */
        t = val * val * val;  /* Calculating cube */
        printf("The cube of %d is %d\n", val, t);
    }
}

int
main(int argc, char *argv[])  /* Allocated in frame for main() */
{
    static int key = 9973;  /* Initialized data segment */
    static char mbuf[10240000];  /* Uninitialized data segment */
    char *p;  /* Allocated in frame for main() */

    p = malloc(1024);  /* Points to memory in heap segment */
    doCalc(key);
    exit(EXIT_SUCCESS);
}

