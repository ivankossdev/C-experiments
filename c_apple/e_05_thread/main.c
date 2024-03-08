#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

void * func_1(void * arg){
	for(int i = 0; i < 5; i++){
		printf("func_1 sleep %d sec string %d\n", *(unsigned int*)arg, i);
		sleep(*(unsigned int*)arg);
	}

	return NULL;
}

void * func_2(void * arg){
	sleep(4);
	puts(arg);

	return NULL;
}

int main(int argc, char* argv[])
{	
	pthread_t functhrd_1, functhrd_2, functhrd_3;
	printf("Start programm\n");	
	int a, b;

	a = 1;
	b = 2;
	char str[32] = "func_2 string argument";
	pthread_create(&functhrd_1, NULL, func_1, &a );
	pthread_create(&functhrd_2, NULL, func_1, &b );
	pthread_create(&functhrd_3, NULL, func_2, str );
	pthread_exit(NULL);
    printf("End...\n");

	return 0;
}
