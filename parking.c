#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

struct parkCar {
    int carNum;
    int isDisabled;
    time_t timeArrival;
    time_t timeDeparture;
};

struct place {
    int isOccup;
    int isDisabled;
    double hourlyRate;
    struct parkCar cars;
};

char* dateString(time_t raw_time) {
    char *string = (char*)malloc(11);
    struct tm *time_info = localtime(&raw_time);
    sprintf(string, "%02d/%02d/%d", 
            time_info->tm_mday, 
            time_info->tm_mon + 1,    
            time_info->tm_year + 1900 
            );
    return string;
}

// char* timeString(time_t raw_time) {
//     char *string;
//     struct tm *time_info;
//     time_info = localtime(&raw_time);


//     return string;
// }


int main() {
    time_t raw_time;
    time(&raw_time);
    char *str = (char*)malloc(11);
    str = dateString(raw_time);
    printf("%s", str);
    return 0;
}


knmdnmvkdvkdkmk