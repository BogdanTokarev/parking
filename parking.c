#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define BLUE    "\033[1;34m"
#define RESET   "\033[0m"  // חובה כדי להחזיר את הצבע לרגיל

typedef struct {
    int carNum;
    int isDisabled;
    time_t timeArrival;
    time_t timeDeparture;
} parkCar;

typedef struct {
    int isOccup;
    int isDisabled;
    double hourlyRate;
    parkCar *cars;
    int carsCount;
} place;

void cleanBuffer();
void fakeDataInsert(place *parking);
void showParkingPlacesState(place *parking, int floor);
void freeAllMemory(place *parking);
void interface(place *parkingData);
void placeData(place *parking);
char* dateString(time_t raw_time);
char* timeString(time_t raw_time);
void showIncomesBrief(place *parking);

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

char* timeString(time_t raw_time) {
    char *string = (char*)malloc(11);
    struct tm *time_info = localtime(&raw_time);
    sprintf(string, "%02d:%02d:%02d", 
            time_info->tm_hour, 
            time_info->tm_min,    
            time_info->tm_sec 
            );
    return string;
}

void cleanBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void interface(place *parking) {

    typedef enum {
        SHOW_PARKING = 1,
        PLACE_DATA,
        SHOW_INCOME,
        EXIT = 0
    } option;

    int selection = -1;
    do {
        
        printf("\n--- Parking Management System ---\n");
        printf("\n1 - See Parking places state.\n");    
        printf("2 - See/Edit place data.\n");    
        printf("3 - See encomes brief.\n");    
        printf("0 - End.\n");    
        printf("\n");    
        printf("Your selection --> ");
        scanf("%d", &selection);

        switch (selection) {
            case SHOW_PARKING:
                int floor;
                printf("\nPlease choose floor 0-4 --> ");
                scanf("%d", &floor);
                showParkingPlacesState(parking, floor);
                break;
            case PLACE_DATA:
                placeData(parking);
                break;
            case SHOW_INCOME:
                showIncomesBrief(parking);
                break;
            case EXIT:
                printf("\n>> Goodbye!\n");
                break;
            default:
                printf("\nInvalid option, please try again.\n");
                cleanBuffer();
        }
    }
    while (selection != EXIT);
}

void fakeDataInsert(place *parking) {
    // Total size: 4 Floors * 7 Rows * 3 Columns = 84 spots
    // (Note: Make sure this matches your header file definition)
    int total_spots = 4 * 7 * 3; 

    time_t now = time(NULL);

    for (int i = 0; i < total_spots; i++) {
        // 1. Basic Setup
        parking[i].hourlyRate = 20.0;

        // --- NEW LOGIC START: SET DISABLED SPOTS ---
        
        // Calculate where we are inside the floor
        int spotsPerFloor = 21; // 7 rows * 3 cols
        int spotsPerRow = 3;

        // Get the index relative to the current floor (0-20)
        int indexInFloor = i % spotsPerFloor;
        
        // Calculate the actual row number (0-6)
        int currentRow = indexInFloor / spotsPerRow;

        // Check if this is the 4th row (Index 3: 0, 1, 2, [3], 4, 5, 6)
        if (currentRow == 3) {
            parking[i].isDisabled = 1;
        } else {
            parking[i].isDisabled = 0;
        }
        // --- NEW LOGIC END ---

        // 3. Initialize pointer
        parking[i].cars = NULL;
        parking[i].carsCount = 0;

        // 4. Occupancy Logic (Remaining code is the same)
        if ((rand() % 100) < 60) {
            parking[i].isOccup = 1;

            int logSize = 1 + (rand() % 3); 
            parking[i].cars = (parkCar*)malloc(logSize * sizeof(parkCar));
            parking[i].carsCount = logSize;

            for (int k = 0; k < logSize; k++) {
                parking[i].cars[k].carNum = 1000000 + (rand() % 9000000);

                // Handle Disabled Car Logic
                if (parking[i].isDisabled) {
                    parking[i].cars[k].isDisabled = 1;
                } else {
                    parking[i].cars[k].isDisabled = ((rand() % 100) < 5) ? 1 : 0;
                }

                // Handle Time
                if (k == logSize - 1) {
                    // Current Car
                    int seconds_ago = rand() % 14400;
                    parking[i].cars[k].timeArrival = now - seconds_ago;
                    parking[i].cars[k].timeDeparture = 0; 
                } 
                else {
                    // History Car
                    int offset = (logSize - k) * 5000; 
                    parking[i].cars[k].timeArrival = now - 86400 + offset; 
                    parking[i].cars[k].timeDeparture = parking[i].cars[k].timeArrival + 3600; 
                }
            }
        } 
        else {
            parking[i].isOccup = 0;
            parking[i].cars = NULL;
            parking[i].carsCount = 0;
        }
    }
}

void showParkingPlacesState(place *parking, int floor) {
    // 1. Validate floor input
    if (floor < 0 || floor > 4) {
        printf("Error: Floor must be between 0 and 4.\n");
        return;
    }

    printf("\n--- Matrix View: Floor %d ---\n", floor);
    printf("\n        <--     <--       \n");
    
    int startIndex = (floor) * 21; 

    for (int r = 0; r < 7; r++) {       
        // הדפסת החצים בצד שמאל (Left side arrows)
        if (r == 1 || r == 4) {   printf("  | ");   }
        else if (r == 2 || r == 5) {   printf("  v ");   }
        else {  printf("    ");   }

        for (int c = 0; c < 3; c++) {   
            
            int currentPos = startIndex + (r * 3) + c;
            
            // --- השינוי המרכזי כאן ---
            // במקום לבדוק את מספר השורה (r==3), אנו בודקים את תכונת החניה
            if (parking[currentPos].isDisabled) {
                // חניית נכים: סוגריים כחולים
                if (parking[currentPos].isOccup) {
                    printf(BLUE "[" RESET "o=o" BLUE "] " RESET);
                } else {
                    printf(BLUE "[" RESET "   " BLUE "] " RESET);
                }
            } 
            else {
                // חניה רגילה: סוגריים רגילים
                if (parking[currentPos].isOccup) {
                    printf("[o=o] ");
                } else {
                    printf("[   ] ");
                }
            }

            // הדפסת החצים בין הרכבים (שומר על העיצוב שלך)
            if (r == 1 || r == 4) {
                printf("^ "); 
            } 
            else if (r == 2 || r == 5) {
                printf("| "); 
            } 
            else {
                printf("  "); 
            }
        }
        printf("\n"); 
    }
    printf(" >>     -->     -->\n");
}

void freeParkingMemory(place *parking) {
    for (int i = 0; i < 84; i++) {
        if (parking[i].cars != NULL) {
            free(parking[i].cars); // Free the dynamic array
            parking[i].cars = NULL;
        }
    }
    printf("\n>> Memory cleaned up. Exiting.\n");
}

void placeData(place *parking) {
    int floor_ = -1, place;
    do {
        printf("\nPlease choose places floor (0-4)--> ");
        scanf("%d", &floor_);
        if (floor_ < 0 || floor_ > 4) {
            floor_ = -1;
            printf("\nFloor must be a number between 0-4!\n");
            cleanBuffer();
        }
    }
    while (floor_ == -1);

    char placeStr[3] = "";
    do {
        printf("\nPlease choose exact place (1-3/1-7)--> ");
        scanf("%s", placeStr);
        if (!isdigit(placeStr[0]) || !isdigit(placeStr[2]) || placeStr[1] != '/') {
            placeStr[0] = '\0';
            printf("\nPlace must include two numbers and a slash between them! (1-3/1-7)\n");
            cleanBuffer();
        }
        else if (placeStr[0] - '0' < 1 || placeStr[0] - '0' > 3 || placeStr[2] - '0' < 1 || placeStr[2] - '0' > 7) {
            placeStr[0] = '\0';
            printf("\nPlace must include two numbers and a slash between them! (1-3/1-7)\n");
            cleanBuffer();
        }
    }
    while (placeStr[0] == '\0');

    int colInput = placeStr[0] - '0';
    int rowInput = placeStr[2] - '0'; 

    place = (floor_ * 21) + ((rowInput - 1) * 3) + (colInput - 1);

    // interface
    int selection;
    typedef enum {
            DISABLED_STATE = 1,
            HOURLY_RATE,
            FULL_DATA,
            EXIT = 0
        } option;
    do {
        printf("\nWhat do you want to do?\n");
        printf("\n1 - Change disabled state.\n");
        printf("2 - Change hourly rate.\n");
        printf("3 - See full place data.\n");
        printf("0 - Go Back.\n");
        printf("\nYour selection --> ");
        scanf("%d",&selection);

        switch(selection) {
            case DISABLED_STATE:
                int choose;
                printf("Choose 1(True) or 0(False) --> ");
                scanf("%d", &choose);
                parking[place].isDisabled = choose;
                break;
            case HOURLY_RATE:
                double rate = -1;
                do {
                    printf("\nEnter new hourly rate -->");
                    scanf("%lf", &rate);
                    if (rate < 0) {
                        printf("\nPlease enter correct rate!\n");
                    }
                }
                while (rate < 0);
                parking[place].hourlyRate = rate;
                break;
            case FULL_DATA:
                printf("\n\tParameter\tTrue/False\n");
                printf("-----------------------------------------\n");
                if (parking[place].isOccup) {   printf("\tOccuped:\tTrue\n");    }
                else {   printf("\tOccuped:\tFalse\n");   }
                if (parking[place].isDisabled) {  printf("\tFor Disabled:\tTrue\n");   }
                else {   printf("\tFor Disabled:\tFalse\n");   }
                printf("\tHourly Rate:\t%.2lf\n", parking[place].hourlyRate);
                printf("\nParking Data:\n");
                if (parking[place].carsCount == 0) {
                    printf("\n\t   There are no cars were parked.\n");
                }
                for (int i = 0; i < parking[place].carsCount; i++) {
                    printf("\t%d) Car No:\t%d\n", i + 1, parking[place].cars[i].carNum);

                    if (parking[place].cars[i].isDisabled) {  printf("\tDisabled Car:\tTrue\n");   }
                    else {   printf("\tDisabled Car:\tFalse\n");   }
                    printf("\t   Arrival Time:\t%s %s\n", dateString(parking[place].cars[i].timeArrival), timeString(parking[place].cars[i].timeArrival));
                    if (parking[place].cars[i].timeDeparture == 0) {
                        printf("\t   Departure Time:\tThe car hasn't departed yet.");
                    }
                    else {   printf("\t   Departure Time:\t%s %s\n", dateString(parking[place].cars[i].timeDeparture), timeString(parking[place].cars[i].timeDeparture));   }
                }
                break;
            case EXIT:
                break;
            default:
                printf("\nInvalid option, please try again.\n");
                cleanBuffer();
                break;
        }
    }
    while (selection != EXIT);
}

void showIncomesBrief(place *parking) {
    // 1. Array to accumulate income per day
    double incomePerDay[366] = {0}; 
    time_t dayTimestamps[366] = {0}; 
    
    int totalSpots = 84; 
    double grandTotal = 0;
    int hasData = 0;

    // Get current time ONCE to use for all active cars
    time_t now = time(NULL);

    // --- STEP 1: CALCULATE & AGGREGATE ---
    for (int i = 0; i < totalSpots; i++) {
        if (parking[i].cars == NULL) continue;

        for (int k = 0; k < parking[i].carsCount; k++) {
            parkCar currentCar = parking[i].cars[k];
            
            time_t endTime;

            // Check: Did the car leave? Or is it still here?
            if (currentCar.timeDeparture > 0) {
                // Case A: Car has already left (History)
                endTime = currentCar.timeDeparture;
            } else {
                // Case B: Car is still parking (Live)
                endTime = now;
            }

            // 1. Calculate Exact Duration in Seconds
            double seconds = difftime(endTime, currentCar.timeArrival);
            
            // 2. Convert to Exact Hours (NO ROUNDING)
            // This allows the price to change every single second
            double exactHours = seconds / 3600.0;
            
            // 3. Calculate Price Proportionale
            // Example: If Rate is 30, and you park 1 minute:
            // 1/60 hours * 30 = 0.50 NIS
            double price = exactHours * parking[i].hourlyRate;

            // 4. Find day index (0-365) to group money by date
            struct tm *lt = localtime(&endTime);
            int dayIndex = lt->tm_yday; 

            // 5. Add to totals
            incomePerDay[dayIndex] += price;
            grandTotal += price;
            
            // Save timestamp so we can print the date later
            dayTimestamps[dayIndex] = endTime;
            hasData = 1; 
        }
    }

    // --- STEP 2: PRINT REPORT ---
    printf("\n   Day      |   Earned   \n");
    printf("------------|------------\n");

    if (!hasData) {
        printf(" No Income  |    0.00    \n");
    } 
    else {
        for (int d = 0; d < 366; d++) {
            if (incomePerDay[d] > 0) {
                struct tm *dateInfo = localtime(&dayTimestamps[d]);
                
                // %.2lf ensures we see the cents updating
                printf(" %02d/%02d/%d |   %.2lf    \n", 
                       dateInfo->tm_mday, 
                       dateInfo->tm_mon + 1, 
                       dateInfo->tm_year + 1900, 
                       incomePerDay[d]); 
            }
        }
    }
    printf("------------|------------\n");
    printf("   Total    |   %.2lf   \n", grandTotal);
    printf("\n");
}

int main() {
    srand(time(NULL)); // Initialize Random Seed

    // 1. Create the static 3D array (The Building)
    place parking[5][7][3];

    // 2. Fill it with fake dynamic data
    // We pass the address of the first element
    printf("Generating fake data with dynamic arrays...\n");
    fakeDataInsert(&parking[0][0][0]);

    // 3. Launch the Interface
    interface(&parking[0][0][0]);

    // 4. Clean up before closing (Free the mallocs)
    freeParkingMemory(&parking[0][0][0]);
    
    return 0;
}