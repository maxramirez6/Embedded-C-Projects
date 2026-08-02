#include <stdio.h>
#include <math.h>

/*
    PROGRAM EXPLANATION

    Imagine an airplane has a sensor that measures how "hard" the air is pushing against it.
    This is called dynamic pressure (q), but you can think of it as:
    the stronger the air pushes, the faster the airplane is moving.

    This program:
    1. Asks the user to enter:
        - how strong the air is pushing (pressure)
        - how dense the air is (density)

    2. Uses a formula to estimate how fast the airplane is moving (airspeed)

    3. Converts that speed into:
        - meters per second (m/s)
        - knots (a unit pilots use)

    4. Checks if the airplane is going too fast (overspeed warning)

    ------------------------------------------------------------

    Normally, a function can only return ONE value.

    But in this program, we want to return MULTIPLE results:
        - airspeed in m/s
        - airspeed in knots
        - overspeed warning

    So instead of returning values, we pass the memory addresses
    of variables into functions.

    This allows the function to directly UPDATE those variables.

    Example:
        &v_ms means "the address of v_ms"
        *v_ms means "go to that address and change the value"

    ------------------------------------------------------------

    Real World Application:

    Systems like this are used in real aircraft to:
        - estimate speed
        - monitor safety limits
        - alert pilots or systems if something is wrong
*/

void compute_airspeed(double q_pa, double rho, double *v_ms, double *v_knots);
void check_overspeed(double v_knots, int *overspeed_flag);
void print_report(double q_pa, double rho, double v_ms, double v_knots, int overspeed_flag);

int main(void) {
    double q_pa = 0.0;     /* pressure from the sensor */
    double rho = 1.225;    /* air density (default sea level) */

    double v_ms = 0.0;      /* speed in meters per second */
    double v_knots = 0.0;   /* speed in knots */
    int overspeed_flag = 0; /* 0 = safe, 1 = too fast */

    printf("Airspeed Estimator (Pointers Demo)\n");

    printf("Enter pressure value (Pa): ");
    scanf("%lf", &q_pa);

    printf("Enter air density (kg/m^3): ");
    scanf("%lf", &rho);

    /*
        We pass ADDRESSES using & so the function can MODIFY these variables.
    */
    compute_airspeed(q_pa, rho, &v_ms, &v_knots);

    /*
        Again, we pass the address so the function can update the flag.
    */
    check_overspeed(v_knots, &overspeed_flag);

    print_report(q_pa, rho, v_ms, v_knots, overspeed_flag);

    return 0;
}

/*
    Computes airspeed and writes results into v_ms and v_knots.

    *v_ms means:
        go to the memory location and store the computed speed

    This is how functions "return multiple values" using pointers.
*/
void compute_airspeed(double q_pa, double rho, double *v_ms, double *v_knots) {
    double v = sqrt((2.0 * q_pa) / rho);

    *v_ms = v;
    *v_knots = v * 1.94384;
}

/*
    Checks if speed is too high and updates overspeed_flag.

    *overspeed_flag = 1 means:
        write "true" into the variable in main()
*/
void check_overspeed(double v_knots, int *overspeed_flag) {
    if (v_knots > 250.0) {
        *overspeed_flag = 1;
    } else {
        *overspeed_flag = 0;
    }
}

/*
    Prints the final results.
*/
void print_report(double q_pa, double rho, double v_ms, double v_knots, int overspeed_flag) {
    printf("\n--- Airspeed Report ---\n");
    printf("Pressure: %.2lf Pa\n", q_pa);
    printf("Density: %.4lf kg/m^3\n", rho);
    printf("Speed: %.2lf m/s\n", v_ms);
    printf("Speed: %.2lf knots\n", v_knots);

    if (overspeed_flag == 1) {
        printf("Status: WARNING - Too fast!\n");
    } else {
        printf("Status: Safe speed\n");
    }
}