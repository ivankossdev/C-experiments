#include <stdio.h>
#include <string.h>

void MyOpenFile(char *fileName){

	// Открываем файл на чтение
	FILE * fp= fopen(fileName, "r");
	
	char c;
	// Если нет файла, создаем новый 
    if(fp==NULL)
    {
        FILE * fp = fopen(fileName, "w");
    }
    else{
    	printf("File %s is open\n", fileName);
    	while((c=getc(fp))!= EOF)
        {
            printf("%c", c);
        }
	}
    
    // Закрываем файл
    fclose(fp);
}


