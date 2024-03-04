#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <unistd.h>

int Get5(void){
	return 5; 
}

int max(int a, int b){
	if (a > b)
		return a;
	else 
		return b;
}

int min(int a, int b){
		if (a < b)
		return a;
	else 
		return b;
}

typedef int (*TFunc)(int, int);

int GetOne(int mas[], TFunc fn){
	int val = mas[0];
	if(fn != NULL){
		for(int i = 0; i < 10; i++){
			val = fn(val, mas[i]);
		}
	}

	
	return val; 
}

int main(int argc, char* argv[]) {
	printf("Start programm\n");
	// printf("%d\n", Get5());

	// int (*func)();
	// func = Get5;

	// printf("%d\n", func());

	// int (*myfunc)(int, int);
	// myfunc = max;

	// printf("%d\n", myfunc(3, 8));

	// TFunc tfunc = min;
	// printf("%d\n", tfunc(3, 8));

	int a[10] = {100, 2, 3, 4, 500, 6, 7, 8, 9, 10};
	printf("%d\n", GetOne(a, NULL));
	printf("%d\n", GetOne(a, max));
	printf("%d\n", GetOne(a, min));

	TFunc array_func[2] = {max, min}; 
	
	for(int i = 0; i < 2; i++)
		printf("%d\n", array_func[i](2, 3));

	return 0;
}
