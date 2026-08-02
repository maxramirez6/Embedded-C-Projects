#include <stdio.h>

/* Assigment 3: Engineering Mission Console: Drone
Payload & Flight Safety Simulator

===============================================
Done Payload Simulation:    
 Collect mission inputs from the user
● Perform engineering calculations
● Apply safety rules
● Output a professional mission report
================================================ */


char drone_model;
double payload_weight;
double drone_weight;
double flight_dist;
double wind_speed;
int battery_percentage;
int num_checkpoints;

//  Compute total weight of the drone and payload
double compute_total_weight() {
    double total_weight = drone_weight + payload_weight; // add drone weight and payload weight to get total weight
    return total_weight;
}
// Compute the base battery drain based on flight distance, weight, and wind speed
double compute_base_drain() {
    double total_weight = compute_total_weight();
    double base_drain = flight_dist * 2.2 ;  // Base drain per km
    double weight_pentalty = total_weight * 0.8;  // Additional drain per kg
    double wind_penalty = wind_speed * 1.5;  // Additional drain per m/s of wind
    return base_drain + weight_pentalty + wind_penalty;
    
}
// Compute the remaining battery percentage after the flight
double remain_battery() {
    double base_drain = compute_base_drain(); // Calculate the base battery drain
    double remaining_battery = battery_percentage - base_drain; // Subtract the base drain from the initial battery percentage to get remaining battery
    return remaining_battery;
}
// Compute the average battery drain per checkpoint
double avg_drain_per_checkpoint() {
    double base_drain = compute_base_drain();// Calculate the base battery drain
    double avg_drain = (double)base_drain / num_checkpoints;// Divide the base drain by the number of checkpoints to get the average drain per checkpoint
    return avg_drain;
}
// Apply a safety buffer to the remaining battery percentage
void apply_saftey_buffer(double *remaining_battery){
    *remaining_battery = *remaining_battery - 5.0; // Apply a safety buffer of 5% to the remaining battery
}

// Function to get user input for the drone mission parameters
void getInput() {
    printf("Enter drone model (A,B,C):");
    scanf(" %c", &drone_model);
    printf("Enter payload weight (kg):");
    scanf("%lf", &payload_weight);
    printf("Enter drone weight (kg):");
    scanf("%lf", &drone_weight);
    printf("Enter flight distance (km):");
    scanf("%lf", &flight_dist);
    printf("Enter wind speed (m/s):");
    scanf("%lf", &wind_speed);
    printf("Enter battery percentage (0-100):");
    scanf("%d", &battery_percentage);
    do {
       printf("Enter number of checkpoints (must be greater than 0):");
         scanf("%d", &num_checkpoints);
         if (num_checkpoints <= 0) {
            printf("Invalid input. Number of checkpoints must be greater than 0.\n");
         }
    } while (num_checkpoints <= 0);
}

// Function to determine the mission status based on the drone model, total weight, wind speed, and remaining battery
void determine_status ();
int main(void) {
    int choice;
    do {
    printf("-------------Drone Mission Console-------------\n");
    printf("1) Run mission simulation\n");
    printf("2) Exit\n");
    printf("Enter your choice:");
    scanf("%d", &choice);
    printf("----------------------------------------------\n");

    if (choice ==1 ) {
        getInput();
        double total_weight = compute_total_weight();
        double remaining_battery = remain_battery();
        double avg_drain = avg_drain_per_checkpoint();
        apply_saftey_buffer(&remaining_battery);

        printf("\n--- Mission Report ---\n");
        printf("Drone Model: %c\n", drone_model);
        printf("Payload Weight: %.2lf kg\n", payload_weight);
        printf("Drone Weight: %.2lf kg\n", drone_weight);
        printf("Flight Distance: %.2lf km\n", flight_dist);
        printf("Wind Speed: %.2lf m/s\n", wind_speed);
        printf("Battery Percentage: %d%%\n", battery_percentage);
        printf("Number of Checkpoints: %d\n", num_checkpoints);
        printf("Total Weight: %.2lf kg\n", total_weight);
        printf("Estimated Battery Drain: %.2lf%%\n", compute_base_drain());
        printf("Remaining Battery After Flight: %.2lf%%\n", remaining_battery);
        printf("Average Battery Drain per Checkpoint: %.2lf%%\n", avg_drain);
        determine_status();
    }
    else if (choice == 2) {
        printf("Exiting program. Goodbye!\n");
    }
    else {
        printf("Exiting program. Goodbye!\n");
    }
 } while (choice != 2);

    return 0;


}
// Function to determine the mission status based on the drone model, total weight, wind speed, and remaining battery
void determine_status() {
    double total_weight = compute_total_weight();
    double remaining_battery = remain_battery();


// Check the conditions for mission failure based on drone model, total weight, wind speed, and remaining battery
    if(drone_model == 'A' && total_weight > 6.0 ) {
        printf("MISSION FAIL (Overweight)\n");
    }
    else if (drone_model == 'B' && total_weight > 8.5) {
        printf("MISSION FAIL (Overweight)\n");
    }
    else if (drone_model == 'C' && total_weight > 11.0) {
        printf("MISSION FAIL (Overweight)\n");
    }
    else if (wind_speed > 12.0) {
        printf("MISSION FAIL (Unsafe Wind Conditions)\n");
    }
    else if (remaining_battery < 20.0) {
        printf("MISSION FAIL (Insufficient Battery)\n");
    }
    else {
        printf("MISSION SUCCESS\n");
    }
}
    
