#include <stdio.h>

/*

    A drone collects altitude readings over time.

    Engineers analyze this data to:
    - understand flight behavior
    - detect unsafe altitude conditions
    - compute statistics like average, min, and max

    This program simulates that system using:
    - Arrays (to store multiple readings)
    - Pointers (to access and modify memory)
*/

void inputData(int *data, int size);
void printData(int *data, int size);
double computeAverage(int *data, int size);
void findMinMax(int *data, int size, int *minVal, int *maxVal);

int main(void) {

    const int SIZE = 5;   // number of altitude readings

    int altitude[SIZE];   // array storing altitude data

    int minAlt = 0;       // will store minimum value
    int maxAlt = 0;       // will store maximum value

    printf("Drone Altitude Data Analyzer (C Version)\n\n");

    inputData(altitude, SIZE);      // pass array to function
    printData(altitude, SIZE);      // display readings

    double avg = computeAverage(altitude, SIZE);   // compute average

    /*
        Pass ADDRESSES so function can modify values
    */
    findMinMax(altitude, SIZE, &minAlt, &maxAlt);

    printf("\n--- Analysis ---\n");
    printf("Average Altitude: %.2lf meters\n", avg);
    printf("Minimum Altitude: %d meters\n", minAlt);
    printf("Maximum Altitude: %d meters\n", maxAlt);

    return 0;
}


/*
    ============================================================
    FUNCTION: inputData
    ============================================================

    PURPOSE:
    - Collect altitude readings from the user

    PARAMETERS:
    - data: pointer to the first element of the array
    - size: number of elements


*/

void inputData(int *data, int size) {

    for (int i = 0; i < size; i++) {
        // Loop from index 0 to size - 1

        printf("Enter altitude reading %d: ", i + 1);
        // Display prompt (i+1 makes it human-friendly)

        scanf("%d", (data + i));
        /*
            (data + i):
                gives the ADDRESS of the i-th element

            scanf requires an address to store input

            So this line stores the input directly into the array

            Equivalent to:
                scanf("%d", &data[i]);
        */
    }
}


/*
    ============================================================
    FUNCTION: printData
    ============================================================

    PURPOSE:
    - Display all altitude readings

    Demonstrates how to READ values using pointers
*/

void printData(int *data, int size) {

    printf("\n--- Altitude Readings ---\n");

    for (int i = 0; i < size; i++) {
        // Loop through each element

        printf("Reading %d: %d meters\n", i + 1, *(data + i));
        /*
            *(data + i):
                go to memory location i positions ahead
                and retrieve the value

            Same as:
                data[i]
        */
    }
}


/*
    ============================================================
    FUNCTION: computeAverage
    ============================================================

    PURPOSE:
    - Compute the average altitude

    Uses pointer arithmetic to sum values
*/

double computeAverage(int *data, int size) {

    int sum = 0;
    // Initialize sum to 0

    for (int i = 0; i < size; i++) {
        // Loop through all elements

        sum += *(data + i);
        /*
            *(data + i):
                accesses the i-th value

            sum += value:
                adds it to running total
        */
    }

    return (double)sum / size;
    /*
        (double)sum:
            converts integer sum to double

        Prevents integer division

        Then divide by size to get average
    */
}


/*
    ============================================================
    FUNCTION: findMinMax
    ============================================================

    PURPOSE:
    - Find minimum and maximum altitude

    PARAMETERS:
    - data: pointer to array
    - minVal: pointer to where we store minimum
    - maxVal: pointer to where we store maximum

    
*/

void findMinMax(int *data, int size, int *minVal, int *maxVal) {

    *minVal = *data;
    /*
        *data:
            first element (data[0])

        *minVal:
            writes value into minAlt in main()
    */

    *maxVal = *data;
    // Initialize max value to first element

    for (int i = 1; i < size; i++) {
        // Start from index 1 (second element)

        if (*(data + i) < *minVal) {
            // If current value is smaller than min

            *minVal = *(data + i);
            // Update minimum value
        }

        if (*(data + i) > *maxVal) {
            // If current value is larger than max

            *maxVal = *(data + i);
            // Update maximum value
        }
    }
}