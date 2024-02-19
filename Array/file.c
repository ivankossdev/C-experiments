#include <stdio.h>
#include <string.h>

void MyOpenFile(char *fileName){
	printf("%s\n", fileName);
	FILE * fp= fopen(fileName, "r");
    if(fp==NULL)
    {
        FILE * fp = fopen(fileName, "w");
    }
     
    fclose(fp);
}
