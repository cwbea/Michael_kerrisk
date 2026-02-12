#include <stdio.h>

int main() {
    int *ptr = NULL;
    *ptr = 42; // causes segmentation fault
    return 0;
}

