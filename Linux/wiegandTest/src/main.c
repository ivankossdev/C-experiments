#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "conv.h"


int main() {
    strcpy(rawString, "1A0000000000000002363647");
    printf("Raw data [%s]\n", rawString);
    int* data = hexToIntArray(rawString);
    
    for(int i = 0; i < 12; i++){
        printf("%x ", data[i]);
    }
    printf("\n");

    return 0;
}