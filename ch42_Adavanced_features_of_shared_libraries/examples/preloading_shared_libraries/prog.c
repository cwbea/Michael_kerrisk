#include <stdlib.h>

/* Declare external functions defined in our library */
void x1(void);
void x2(void);

int main(void)
{
    x1();
    x2();
    exit(EXIT_SUCCESS);
}

