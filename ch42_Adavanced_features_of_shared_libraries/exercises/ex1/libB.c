#include <stdio.h>

void foo(void);   // declare foo() from libA

void bar(void) {
    printf("libB: bar() calling foo()\n");
    foo();  // call the function from libA
}

