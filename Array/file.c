#include <stdio.h>
#include <string.h>

void CreateFontCode(char *fileName){

	// Открываем файл на чтение
	FILE * fp= fopen(fileName, "r");
	
	char c;
	int i, one, temp, simvolCode[8];
	temp = 0; one = 0;
	
	// Если нет файла, создаем новый 
    if(fp==NULL)
    {
        FILE * fp = fopen(fileName, "w");
    }
    else{
    	one = 7;
    	i = 0;
    	printf("File %s is open\n", fileName);
    	while((c=getc(fp))!= EOF)
        {
            switch (c){
            	case '-': printf(" "); one--; break;
            	case '*': printf("@"); temp |= (1 << one); one--; break;
            	case '\n': printf("\n"); simvolCode[i] = temp; temp = 0; i++; one = 7; break;
			}
        }
	}
	
    // Закрываем файл
    fclose(fp);
    for(i = 0; i < 8; i++){
    	printf("0x%x ", simvolCode[i]);
	}
    printf("\n");
}


