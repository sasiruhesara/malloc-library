#include <stdio.h>
#include "24000787_mymalloc.h"

int main() {
    int *a = (int *)MyMalloc(sizeof(int));
    *a = 10;

    int *b = (int *)MyMalloc(sizeof(int));
    *b = 20;

    printf("%d %d\n", *a, *b);

    MyFree(a);
    MyFree(b);


    return 0;
}
