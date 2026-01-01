#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

char rawString[25] = {'\0'};
int hexCharToInt(char c);
void hexToBin (char* data); 

int main() {
    strcpy(rawString, "1A0000000000000002363647");
    printf("Raw data [%s]\n", rawString);
    hexToBin(rawString);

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

void hexToBin (char* data){

    for(int i = 0; i < (int)strlen(data); i++){
        int bin0 = 0; int bin1 = 0; int c = 0;
        if(!(i % 2)){
            bin0 |= hexCharToInt(rawString[i]); 
            
        }
        else{
            bin1 |= hexCharToInt(rawString[i]); 
            c++;
        }
        printf("%x", bin0 | bin1);
        if(i % 2)
            printf(" ");
    }
    printf("\n");
}