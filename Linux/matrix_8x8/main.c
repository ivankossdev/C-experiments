#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <stdbool.h>
#include "shape.h"
#include "font.h"
#include "display.h"

void TestDoWhile(int c){
    do{
        printf("c = %d\n", c);
    }while(--c);
}

int main(int argc, char* argv[]) {
    
    PrintString("g", false);
	return 0;
} 