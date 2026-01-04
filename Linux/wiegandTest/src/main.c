#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "conv.h"

int main() {
    strcpy(rawString, "1A0000000000000002363647");
    printf("Raw data\n%s\n", rawString);
    char* toBin = IntToBin(hexToIntArray(rawString));
    print12ByteString(toBin);
    return 0;
}

void getFacilityCode(){

}
