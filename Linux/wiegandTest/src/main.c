#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

char rawString[25] = {'\0'};
int hexCharToInt(char c);
int* hexToBin (char* data); 

int main() {
    strcpy(rawString, "1A0000000000000002363647");
    printf("Raw data [%s]\n", rawString);
    int* data = hexToBin(rawString);
    for(int i = 0; i < 12; i++){
        printf("%x ", data[i]);
    }
    printf("\n");

    return 0;
}

int hexCharToInt(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    } else if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    } else if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
   
    return -1; 
}

int* hexToBin (char* data){

    int* outData = calloc(12, sizeof(int));
    int arrayCount = 0;
    for(int i = 0; i < (int)strlen(data); i++){
        if(!(i % 2))
            outData[arrayCount] = hexCharToInt(rawString[i]) << 4;
        else 
            outData[arrayCount] |= hexCharToInt(rawString[i]);
        
        if(i % 2) 
            arrayCount++;
    }
    return outData; 
}