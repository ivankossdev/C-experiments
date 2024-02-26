#include <stdio.h>
#include <string.h>
#pragma warning(disable : 4996)

void WriteFontCode(char *fileName, char *string);

void CreateFontCode(char *fileName){

	// Открываем файл на чтение
	FILE * fp= fopen(fileName, "r");
	
	char c, result[64] = {'\0'};
	int i, one, temp, simvolCode[8] = {'\0'};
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
            	case '*': printf("@"); temp |= (1 << one);  one--; break;
            	case '\n': printf("\n"); simvolCode[i] = temp; temp = 0; i++; one = 7; break;
			}
        }
	}
	
	// Закрываем файл
	fclose(fp); 
	
	// Формируем строку для записи в файл 
	char buf[6] = {'\0'};
	strcpy(result, "Simvol code ");
    for(i = 0; i < 8; i++){
		if (simvolCode[i] < 16)
    		sprintf(buf, "0x0%x ", simvolCode[i]);
		else
			sprintf(buf, "0x%x ", simvolCode[i]);
		strcat(result, buf);
	}
	
	WriteFontCode("_font_sample.txt", result);
    printf("\n");
}

void WriteFontCode(char *fileName, char *string){

	FILE * fp= fopen(fileName, "a");
	int i;
	
	if (fp){
		for(i = 0; i < strlen(string); i++){
			putc(string[i], fp);
		}
		fclose(fp);
	}
	
	printf("\n%s", string);
}






