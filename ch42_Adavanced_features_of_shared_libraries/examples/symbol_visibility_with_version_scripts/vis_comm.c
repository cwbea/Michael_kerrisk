#include <stdio.h>

// declarations of symbols defined in other objects 
void vis_f1(void);
void vis_f2(void);

// an internal helper we want hidden 
static void vis_hidden(void)
{
    printf("vis_hidden: I'm internal\n");
}

// a public-ish function we may want to hide via version script 
void vis_comm(void)
{
    printf("vis_comm: calling f1 and f2\n");
    vis_f1();
    vis_f2();
    vis_hidden();
}

