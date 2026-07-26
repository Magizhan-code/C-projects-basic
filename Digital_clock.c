#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#ifdef _WIN32
    #include <windows.h>
    #define SLEEP_MS(ms) Sleep(ms)
#else
    #include <unistd.h>
    #define SLEEP_MS(ms) usleep((ms) * 1000)
#endif

int main(){
    time_t rawtime = 0;   //Epoch Jan 1 1970

    struct tm *pTime = NULL;  //Declaring it to null because it can cause unexpected error

    bool isRunning = true;

    printf("------Digital Clock------\n");

    while(isRunning){

        time(&rawtime); // it will return time in seconds passed since Epoch

        pTime = localtime(&rawtime);

        
        if (pTime != NULL) {
            printf("\r%02d:%02d:%02d", pTime->tm_hour, pTime->tm_min, pTime->tm_sec);//Deference the pointer and then print current hour,min,sec
            fflush(stdout); // Force instant output update
        }
        
        SLEEP_MS(1000);
    }

    return 0;

}