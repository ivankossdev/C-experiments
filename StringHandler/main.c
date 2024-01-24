#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void StringHandler(char *str);
char data[32] = {0};

char* StringArray(char *str, char *tail){

    const size = strlen(str) + strlen(tail);
	char *gluesting[size];

	strcat(gluesting, str);
	strcat(gluesting, tail);

	printf("%s\n", gluesting);
	return gluesting;
	
}

int main(int argc, char *argv[]) {
	
	int i, y;
	for(y = 0; y < 8; y++){
		i |= 1 << y;
		printf("i = %d\n", i);
	}
	
	i &= ~(1<<7);
	printf("i = %d\n", i);

	return 0;
}



void StringHandler(char *str){
	
	int i = 0, y = 0, c = 2; 
	int val[3] = {0};
	
	for(i = 0; i < 3; i++){
		for(y = 0; y < 2; y++){
			if (!(c % 2)){
				val[i] = (str[c] & 0x0f) * 10 + (str[c + 1] & 0x0f); 
			}
			c++;	
		}
		
		printf("Val[%d] = %d\r\n", i, val[i]);
	}
}
