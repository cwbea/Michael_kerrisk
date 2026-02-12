#include <stdio.h>

int main() {
    int x = 10;
    int y = 20;
    int *p = &x;

    printf("DEBUG: x = %d, y = %d\n", x, y);
    printf("DEBUG: p points to address %p, value = %d\n", (void*)p, *p);

    *p = 15;  // change x through pointer

    printf("DEBUG: after changing *p, x = %d\n", x);

    return 0;
}

