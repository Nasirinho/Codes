#include "types.h"
#include "stat.h"
#include "user.h"

#define PGSIZE 4096

int
main(void)
{
char *buf;
uint mask;

buf = sbrk(8 * PGSIZE);

if((int)buf < 0){
printf(1, "allocation failed.\n");
exit();
}

pgaccess(buf, 8, &mask);

volatile char *p;
p = buf;
*p;

p = buf + 3 * PGSIZE;
*p = 1;

p = buf + 7 * PGSIZE;
*p = 1;

pgaccess(buf, 8, &mask);
printf(1, "mask1 = 0x%x\n", mask);

pgaccess(buf, 8, &mask);
printf(1, "mask2 = 0x%x\n", mask);

p = buf + 3 * PGSIZE;
*p = 2;

pgaccess(buf, 8, &mask);
printf(1, "mask3 = 0x%x\n", mask);

char *buf2;

buf2 = sbrk(32 * PGSIZE);
pgaccess(buf2, 32, &mask);

p = buf2 + 31 * PGSIZE;
*p = 1;

pgaccess(buf2, 32, &mask);

printf(1, "mask4 = 0x%x\n", mask);

exit();
}

