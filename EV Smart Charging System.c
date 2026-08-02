#include <stdio.h>

/*
    Industry Product Simulation: EV Smart Charging Assistant

    This program simulates a feature you might see in an EV mobile app:
    - It asks about your battery state and charging setup
    - It estimates charging time
    - It recommends what to do next

*/

double read_double(const char *prompt);
int read_int(const char *prompt);
double estimate_charge_time_hours(double current_pct, double target_pct, double battery_kwh, double charger_kw);
double get_charger_power_kw(int charger_type);
void print_ev_report(double current_pct, double target_pct, double battery_kwh, double charger_kw, double hours);

int main(void) {
    printf("EV Smart Charging Assistant\n");
    printf("This tool estimates charging time and gives a recommendation.\n\n");

    /* User inputs */
    double current_pct = read_double("Enter current battery percent (0 to 100): ");
    double target_pct  = read_double("Enter target battery percent (0 to 100): ");
    double battery_kwh  = read_double("Enter battery capacity in kWh (example: 60): ");

    printf("\nChoose charger type:\n");
    printf("1) Level 1 (120V outlet)\n");
    printf("2) Level 2 (home/public)\n");
    printf("3) DC Fast Charger\n");

    int charger_type = read_int("Enter choice (1-3): ");

    /* Convert charger choice to charger power */
    double charger_kw = get_charger_power_kw(charger_type);

    /* Estimate charging time */
    double hours = estimate_charge_time_hours(current_pct, target_pct, battery_kwh, charger_kw);

    /* Print results */
    print_ev_report(current_pct, target_pct, battery_kwh, charger_kw, hours);

    return 0;
}

/*
    read_double

    Parameter:
    - prompt: a message (string) that will be printed to the user before reading input

    Returns:
    - the numeric value the user typed as a double
*/
double read_double(const char *prompt) {
    double value = 0.0;

    printf("%s", prompt);


    scanf("%lf", &value);

    return value;
}

/*
    read_int

    Parameter:
    - prompt: a message (string) printed before reading the user's input

    Returns:
    - the integer value the user typed
*/
int read_int(const char *prompt) {
    int value = 0;

    printf("%s", prompt);

    /*
        scanf formatting:
        - "%d" means read an int
        - "&value" passes the memory address so scanf can store input there
    */
    scanf("%d", &value);

    return value;
}

/*
    get_charger_power_kw

    Parameter:
    - charger_type: the menu option the user selected
        1 = Level 1 charger
        2 = Level 2 charger
        3 = DC Fast charger

    Returns:
    - an estimated charger power in kilowatts (kW)
*/
double get_charger_power_kw(int charger_type) {
    if (charger_type == 1) {
        return 1.4;   /* Level 1: ~1.4 kW */
    } else if (charger_type == 2) {
        return 7.2;   /* Level 2: ~7.2 kW */
    } else {
        return 50.0;  /* DC Fast: ~50 kW (simplified) */
    }
}

/*
    estimate_charge_time_hours

    Parameters:
    - current_pct: current state of charge (battery %) before charging
    - target_pct: desired state of charge (battery %) after charging
    - battery_kwh: total battery capacity in kilowatt-hours (kWh)
    - charger_kw: charger power in kilowatts (kW)

    Returns:
    - estimated charging time in hours (as a double)

    Notes:
    - This is a simplified estimate
    - It ignores efficiency losses and charging taper at high battery %
*/
double estimate_charge_time_hours(double current_pct, double target_pct, double battery_kwh, double charger_kw) {
    double delta_pct = target_pct - current_pct;

    if (delta_pct <= 0.0) {
        return 0.0; /* No charging needed */
    }

    double energy_needed_kwh = battery_kwh * (delta_pct / 100.0);
    return energy_needed_kwh / charger_kw;
}

/*
    print_ev_report

    Parameters:
    - current_pct: the current battery percentage the user entered
    - target_pct: the target battery percentage the user entered
    - battery_kwh: the battery capacity the user entered (kWh)
    - charger_kw: the charger power chosen by the program (kW)
    - hours: the estimated charging time calculated by the program (hours)

    Returns:
    - nothing (void), because this function's job is only to print output
*/
void print_ev_report(double current_pct, double target_pct, double battery_kwh, double charger_kw, double hours) {
    printf("\n--- EV Charging Report ---\n");
    printf("Battery capacity: %.1lf kWh\n", battery_kwh);
    printf("Charger power:    %.1lf kW\n", charger_kw);
    printf("Current SOC:      %.1lf%%\n", current_pct);
    printf("Target SOC:       %.1lf%%\n", target_pct);

    if (hours <= 0.0) {
        printf("\nEstimated time:   0.00 hours\n");
        printf("Recommendation:   No charging needed (target is already met).\n");
        return;
    }

    printf("\nEstimated time:   %.2lf hours\n", hours);

    /* Product-style recommendation logic */
    if (target_pct >= 90.0 && charger_kw >= 50.0) {
        printf("Recommendation:   Consider stopping around 80%% to reduce fast-charge taper.\n");
    } else if (hours > 6.0) {
        printf("Recommendation:   This is a long session—consider Level 2 or a faster charger.\n");
    } else if (hours > 2.0) {
        printf("Recommendation:   Start charging soon to reach your target on time.\n");
    } else {
        printf("Recommendation:   Quick top-off—charging now is reasonable.\n");
    }
}
