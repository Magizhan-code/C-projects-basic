#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <windows.h>

int main(){
    time_t rawtime = 0;   //Epoch Jan 1 1970

    struct tm *pTime = NULL;  //Declaring it to null because it can cause unexpected error

    bool isRunning = true;

    printf("------Digital Clock------\n");

    while(isRunning){

        time(&rawtime); // it will return time in seconds passed since Epoch

        pTime = localtime(&rawtime);

        
        printf("\r%02d:%02d:%02d",pTime->tm_hour,pTime->tm_min,pTime->tm_sec);
        //Deference the pointer and then print current hour,min,sec

        Sleep(1000);
    }

    return 0;

}