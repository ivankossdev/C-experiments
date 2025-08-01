#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

void Divider();
void Segments(int seg);

int main() {
    printf("Start Programm\n");
    Segments(12800);
    
    // Divider();
    return 0;
}

void Divider(){
    for(int i = 1; i <= 10; i++){
        printf("%d %d\n", i, i % 2);
    }
}

void Segments(int seg){
    int temp = 0; int wtd = 0; 
    
    printf("dig %d \n", seg % 10);
    while(wtd < 10){
        temp = seg / 10;
        if(temp == 0) break;
        printf("dig %d \n", temp % 10);
        seg = temp;
        
        wtd++;
    }
}