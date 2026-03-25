#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int* Bil_Acak(int num) {
    int *Ar;
    int c;

    if (num <= 0)
    return NULL;

    Ar = (int*) malloc(num * sizeof(int));
    srand(time(0));

    for (c = 0; c < num; c++) {
        Ar[c] = rand();
    }
    return Ar;
}

int main() {
    int c;
    int *bil;
    int num = 5;

    bil = Bil_Acak(num);

    for (c = 0; c < num; c++) {
        printf("%d\n", bil[c]);
    }
    free(bil);
    
    return 0;
}