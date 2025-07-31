#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

void Divider();

int main() {
    printf("Start Programm\n");
    Divider();
    return 0;
}

void Divider(){
    for(int i = 1; i <= 10; i++){
        printf("%d %d\n", i, i % 2);
    }
}