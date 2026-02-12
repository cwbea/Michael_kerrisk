#include <stdio.h>

/* Map internal names to versions:
   xyz_old becomes xyz@VER_1
   xyz_new becomes xyz@@VER_2  (@@ means make this the default/strong version)
*/
__asm__(".symver xyz_old,xyz@VER_1");
__asm__(".symver xyz_new,xyz@@VER_2");

void xyz_old(void) { printf("v1 xyz\n"); }
void xyz_new(void) { printf("v2 xyz\n"); }

void pqr(void) { printf("v2 pqr\n"); }   /* exported in VER_2 in script below */

