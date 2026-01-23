#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "conv.h"

#define LEN_ARRAY 3

char *rawCodeCards[LEN_ARRAY] = { "1A0000000000000002363647", "1A00000000000000005295B2", "1A0000000000000000045873" };

int main(int argc, char* argv[]) {
    system("clear");
    for(int i = 0; i < LEN_ARRAY; i++){
        transformation(rawCodeCards[i]);
    }

    return 0;
}
