#include <stdlib.h>

void xyz(void);   /* resolved at link/run time */

int main(int argc, char *argv[])
{
    xyz();
    exit(EXIT_SUCCESS);
}

