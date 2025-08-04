#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

void Divider();
void Segments(int seg);
void Proportion(int pr);

int main() {
    printf("Start Programm\n");
    for(int i = 0; i < 126; i++){
        Proportion(i);
    }
    // Segments(12800);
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

void Proportion(int proc){
    /*
     50     100            45 * 100
    ---- = -----  ->   x = --------
     45      x                50       
    
    50 * x = 45 * 100 
    */
    int x = proc * 100 / 125; 
    printf("%d\n", x);
}