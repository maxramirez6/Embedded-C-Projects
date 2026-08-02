
#include <stdio.h>



typedef struct {
    int    timeSec;          /* time of reading in seconds */
    double speedKmh;         /* vehicle speed in km/h      */
    double frontDistanceM;   /* front obstacle distance    */
    double batteryPercent;   /* battery level as percent   */
} SensorSnapshot;



SensorSnapshot reading[5];   /* array of 5 sensor snapshots */
int size = 5;                /* number of snapshots         */



void   inputSnapshot();
void   printSnapshot();
double calculateAverageSpeed();
void   findMinimums(double *minDistance, double *minBattery);
int    checkDanger();


/* ============================================================
   MAIN FUNCTION

    This program collects sensor data from an autonomous vehicle,
   ============================================================ */

int main(void) {
    int choice;

    do {
        printf("----Autonomous Vehicle Sensor Data Management----\n");
        printf("1. Input Sensor Snapshot\n");
        printf("2. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        printf("----------------------------------------------\n");

        if (choice == 1) {

            /* Variables to store results from findMinimums */
            double minDistance = 0.0;
            double minBattery  = 0.0;

            /* Step 1: collect input from user */
            inputSnapshot();

            /* Step 2: print all snapshots */
            printSnapshot();

            /* Step 3: compute average speed */
            double averageSpeed = calculateAverageSpeed();

            /*
                Pass addresses of minDistance and minBattery so the function
                can write results back into these variables.
                This is PASS BY REFERENCE — pointer use #1.
            */
            findMinimums(&minDistance, &minBattery);

            /* Step 4: display summary */
            printf("\n--- Summary ---\n");
            printf("Average Speed: %.2f km/h\n", averageSpeed);
            printf("Minimum Front Distance: %.2f m\n", minDistance);
            printf("Minimum Battery Level: %.2f%%\n", minBattery);

            /* Step 5: check for dangerous conditions */
            if (checkDanger()) {
                printf("WARNING: Dangerous condition detected.\n");
            } else {
                printf("System Status: All readings within safe range.\n");
            }

        } else if (choice == 2) {
            printf("Exiting program. Goodbye!\n");
        } else {
            printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 2);

    return 0;
}


/* ============================================================
   FUNCTION: inputSnapshot

   Prompts the user to enter each field for all 5 snapshots.
   Uses dot operator because reading[i] gives us the struct.
   ============================================================ */

void inputSnapshot() {
    int i;

    for (i = 0; i < size; ++i) {
        printf("Enter data for Snapshot %d:\n", i + 1);

        printf("Time (seconds): ");
        scanf("%d", &reading[i].timeSec);

        printf("Speed (km/h): ");
        scanf("%lf", &reading[i].speedKmh);

        printf("Front Distance (m): ");
        scanf("%lf", &reading[i].frontDistanceM);

        printf("Battery Percent: ");
        scanf("%lf", &reading[i].batteryPercent);

        printf("\n");
    }
}


/* ============================================================
   FUNCTION: printSnapshot

   Prints each snapshot on one line.

   POINTER USE #2:
   Uses pointer arithmetic notation *(reading + i) to access
   each struct element in the array.
   ============================================================ */

void printSnapshot()
{
    int i;

    printf("--- Sensor Snapshot Report ---\n");

    for (i = 0; i < size; i++) {

        /*
            *(reading + i) is equivalent to reading[i]
            This is pointer arithmetic — satisfies pointer use #2.
        */
        SensorSnapshot s = *(reading + i);

        printf("Snapshot %d: Time=%d sec, Speed=%.1lf km/h, "
               "Front Distance=%.1lf m, Battery=%.1lf%%\n",
               i + 1,
               s.timeSec,
               s.speedKmh,
               s.frontDistanceM,
               s.batteryPercent);
    }

    printf("\n");
}


/* ============================================================
   FUNCTION: calculateAverageSpeed

   Adds up all speedKmh values and divides by size to get
   the average speed across all snapshots.

   Returns:
     double — average speed in km/h
   ============================================================ */

double calculateAverageSpeed()
{
    double sum = 0.0;
    int i;

    for (i = 0; i < size; i++) {
        sum += reading[i].speedKmh; /* accumulate total speed */
    }

    return sum / size; /* divide total by number of snapshots */
}


/* ============================================================
   FUNCTION: findMinimums

   Parameters:
     minDistance — pointer to store the minimum front distance
     minBattery  — pointer to store the minimum battery level

   Uses pointer parameters to return two values back to main().
   *minDistance and *minBattery modify the caller's variables.
   ============================================================ */

void findMinimums(double *minDistance, double *minBattery)
{
    int i;

    /* Initialize both minimums to the first snapshot's values */
    *minDistance = reading[0].frontDistanceM;
    *minBattery  = reading[0].batteryPercent;

    for (i = 1; i < size; i++) {

        /* Update minimum distance if a smaller value is found */
        if (reading[i].frontDistanceM < *minDistance) {
            *minDistance = reading[i].frontDistanceM;
        }

        /* Update minimum battery if a smaller value is found */
        if (reading[i].batteryPercent < *minBattery) {
            *minBattery = reading[i].batteryPercent;
        }
    }
}


/* ============================================================
   FUNCTION: checkDanger

   Returns 1 if any snapshot is dangerous, 0 if all are safe.

   A snapshot is dangerous if:
     - front distance < 5.0 meters, OR
     - battery < 15.0 percent
   ============================================================ */

int checkDanger()
{
    int i;

    for (i = 0; i < size; i++) {

        /* Check both danger conditions for each snapshot */
        if (reading[i].frontDistanceM < 5.0 || reading[i].batteryPercent < 15.0) {
            return 1;   /* dangerous condition found */
        }
    }

    return 0;   /* all readings are safe */
}