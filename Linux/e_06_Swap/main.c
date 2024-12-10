#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <unistd.h>
#include <stdbool.h>



void invert(int* a, int n)
{
    for(int i = 0, j = n-1; i < j; i++, j--)
    {
        int t = a[i];
        a[i] = a[j];
        a[j] = t;
    }  
}

void ShowData(int * array_, int length){
    for(int i = 0; i < length; i++){
        printf("el%d %d\n",i, array_[i]);
    }
    printf("\n");
}

int main(int argc, char* argv[]) {
    int array[6] = { 10, 20, 30, 40, 50, 6};
    ShowData(array, 6);
    invert(array, 6);
    ShowData(array, 6);

	return 0;
}