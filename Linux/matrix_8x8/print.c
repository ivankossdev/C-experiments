#include "print.h"

char * PrintBits(unsigned char * _array, int length){
    int lengthBuffer = (int)strlen("[ ] 0b") + 1;
    char * buffer = calloc((size_t)lengthBuffer, sizeof(unsigned char));
    char * out = calloc((size_t)127, sizeof(unsigned char));

    for(int i = 0; i < length; i++){

        sprintf(buffer, "[%c] 0b", i + '0');
        strncat(out, buffer, lengthBuffer);

        for(int item = 7; item >=0; item--){
            if((*(_array + i) >> item) & 1) { sprintf(buffer, "1"); strncat(out, buffer, 1); }
            else { sprintf(buffer, "0"); strncat(out, buffer, 1); }
        }

        sprintf(buffer, "\n");
        strncat(out, buffer, 1);
    }
    sprintf(buffer, "\n");
    strncat(out, buffer, 1);
    free(buffer); 
    
    return out;
}


void PrintString(char str[], bool slp){

    int i = 0;
    unsigned char * simvol;
    system("clear");
    do{
        simvol = GetSimvolArray(str[i]);
        printf("%s", PrintBits(Rotate(simvol, 8), 8));
        if(slp){
            sleep(1);
            system("clear");
        }
        i++;
    }while(str[i] != '\0');
    free(simvol);
}