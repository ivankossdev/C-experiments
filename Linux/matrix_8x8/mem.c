#include "mem.h"

void ShowData(unsigned char * array_, int length){
    for(int i = 0; i < length; i++){
        printf("el[%d] 0x%x\n",i, array_[i]);
    }
    printf("\n");
}

void DinMemArray(unsigned char * array_, int length){

    unsigned char * res = malloc(length * sizeof(unsigned char));
    
    if (res){
        for(int i = 0; i < length; i++){
            res[i] = array_[i] + 1;
        }
    }
    for(int i = 0; i < length; i++){
        printf("%x\n", res[i]);
    }
    
    free(res);
}


unsigned char * ResultArray(unsigned char array_[], int length){
    unsigned char * res = calloc(length, sizeof(unsigned char));

    for(int i = 0; i < length; i++){
        res[i] = array_[i] + 2;
    }

    return res;
}


void ShowDataInArray(unsigned char * array_, int length){
    unsigned char * res = ResultArray(array_, 3);
    printf("Dynamic memory allocation\n");
    ShowData(res, 3);
    free(res);
}

void Reverse(unsigned char * array, int countElemnts)
{
    for(int i = 0, j = countElemnts-1; i < j; i++, j--)
    {
        int tmp = array[i];
        array[i] = array[j];
        array[j] = tmp;
    }  
}

void DualArray(void){
    int **table;    // указатель для блока памяти для массива указателей
    int *rows;      // указатель для блока памяти для хранения информации по строкам
 
    int rowscount;  // количество строк
    int d;      // вводимое число
     
    // ввод количества строк
    printf("Rows count=");
    scanf("%d", &rowscount);
 
    // выделяем память для двухмерного массива
    table = calloc(rowscount, sizeof(int*));
    rows = malloc(sizeof(int)*rowscount);
    // цикл по строкам
    for (int i = 0; i<rowscount; i++)
    {
        printf("\nColumns count for row %d=", i);
        scanf("%d", &rows[i]);
        table[i] = calloc(rows[i], sizeof(int));
 
        for (int j = 0; j<rows[i]; j++)
        {
            printf("table[%d][%d]=", i, j);
            scanf("%d", &d);
            table[i][j] = d;
        }
    }
    printf("\n");
 
    // вывод введенных чисел на консоль
    for (int i = 0; i<rowscount; i++)
    {
        printf("\n");
 
        for (int j = 0; j<rows[i]; j++)
        {
            printf("%d \t", table[i][j]);
        }
        // освобождение памяти для одной строки
        free(table[i]);
    }
     
    // освобождение памяти
    free(table);
    free(rows);
}