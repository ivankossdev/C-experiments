#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <time.h>

/*
%H возвращает часы
%M возвращает минуты
%S возвращает секунды
%d возвращает номер дня
%m возвращает номер месяца
%h возвращает сокращенное название месяца
%y возвращает год в виде последних двух цифр
%Y возвращает год в виде четырех цифр
%D выводит дату, аналогичен набору спецификаторов %m/%d/%y
%T выводит время, аналогичен набору спецификаторов %H:%M:%S
*/

void ShowDateTime(void){
	time_t mytime = time(NULL);
    struct tm *now = localtime(&mytime);
    printf("Date: %d.%d.%d\n", now->tm_mday, now->tm_mon + 1, now->tm_year + 1900);
    printf("Time: %d:%d:%d\n", now->tm_hour, now->tm_min, now->tm_sec);
}

void ShowTime(void){
	time_t mytime = time(NULL);
    struct tm *now = localtime(&mytime);
    char str[20];
    strftime(str, sizeof(str), "%T", now);
    printf("Time: %s\n", str);
}

int main()
{	
    while(true){
        system("clear");
        ShowTime();
        sleep(1);
    }
	

    return 0;
}
