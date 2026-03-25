#include <stdio.h>

int main() {
    int *ptr; 
    int nilai;         
    int total;

    ptr = &nilai;
    *ptr = 25;
    printf("Variabel saat ini : %d\n", *ptr);

    printf("Masukkan variabel baru: ");
    scanf("%d", &nilai);
    printf("Variabel baru : %d\n", *ptr);

    total = *ptr * 2;
    printf("Variabel total = %d\n", total);

    return 0;
}