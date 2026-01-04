#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "conv.h"

char *p[2] = { "1A0000000000000002363647", "1A00000000000000005295B2" };

int main() {
    for(int i = 0; i < 2; i++){
        transformation(p[i]);
        // strcpy(rawString, p[i]);
        // int *intArray = hexToIntArray(rawString); 
        // getRawData(intArray, FACILITY_CODE);
        // getRawData(intArray, CARD_NUMBER);
    }

    return 0;
}
