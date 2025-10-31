#include <iostream>
#include <cmath>

using namespace std;

//Define the function to be integrated
double func(double x, double integral_coefficient, double volume1_m3, double bore_area_cross_section_m2)
{
    return integral_coefficient / (volume1_m3 + (bore_area_cross_section_m2 * x));
}

//Function to calculate the definite integral using Simpson's 1/3 Rule
double simpsons_rule(double lower_limit, double upper_limit, int num_intervals)
{
    //Input parameters
    const double pi = atan(1.0) * 4.0;
    int energy_or_pressure;
    double volume1_cm3, bore_diameter_mm, pressure_mpa;
    cout << "Enter chamber pressure (MPa): ";
    cin >> pressure_mpa;
    cout << "Enter case volume (cm^3): ";
    cin >> volume1_cm3;
    cout << "Enter bore diameter (mm): ";
    cin >> bore_diameter_mm;
    cout << "Enter 0 to calculate energy, 1 to calculate pressure: ";
    cin >> energy_or_pressure;

    //Handles erroneously inputting a character other than 0 or 1
    if (energy_or_pressure != 0 && energy_or_pressure != 1 || cin.fail())
    {
        cout << "Must enter 0 or 1.\n";
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return 0.0;
    }

    //Pre-calculations for integral
    double volume1_m3 = volume1_cm3 / 1e6;
    double pressure_pa = pressure_mpa * 1e6;
    double bore_area_cross_section_m2 = pi * pow((bore_diameter_mm / 1000.0) / 2.0, 2);
    double overbore_ratio_m = 1 + (volume1_m3 / bore_area_cross_section_m2);
    double integral_coefficient = overbore_ratio_m * bore_area_cross_section_m2 * pressure_pa * volume1_m3; //Equation for energy

    //Equation for pressure
    if (energy_or_pressure == 1)
        integral_coefficient = overbore_ratio_m * pressure_pa * volume1_m3;

    //# of intervals cannot be odd
    if (num_intervals % 2 != 0) 
    {
        cerr << "Error: Number of intervals must be even for Simpson's 1/3 Rule.\n";
        return 0.0;
    }

    double h = (upper_limit - lower_limit) / num_intervals; //Calculate the width of each subinterval (step size)

    //Initialize the integral sum with the first and last terms of the function
    double integral_sum = func(lower_limit, integral_coefficient, volume1_m3, bore_area_cross_section_m2) +
        func(upper_limit, integral_coefficient, volume1_m3, bore_area_cross_section_m2);

    //Loop over the internal points to apply Simpson's Rule
    for (int i = 1; i < num_intervals; ++i) 
    {
        double x_i = lower_limit + i * h;   //Compute the current x value

        //For odd indices, multiply by 4; for even indices, multiply by 2
        if (i % 2 == 1)
            integral_sum += 4 * func(x_i, integral_coefficient, volume1_m3, bore_area_cross_section_m2);
        else
            integral_sum += 2 * func(x_i, integral_coefficient, volume1_m3, bore_area_cross_section_m2);
    }
    return (h / 3.0) * integral_sum;    //Apply Simpson’s 1/3 rule formula to compute the final integral value
}

int main() 
{
    while (true)
    {
        int n = 1000;    //Number of subintervals (must be even)
        double upper_bound, lower_bound;
        cout << "Enter lower bound (0 for muzzle energy) (mm): ";
        cin >> lower_bound;
        cout << "Enter upper bound (barrel length for muzzle energy) (mm): ";
        cin >> upper_bound;

        //Divide by 1000.0 to get meters
        lower_bound /= 1000.0;
        upper_bound /= 1000.0;

        //Send values to function and output result
        double result = simpsons_rule(lower_bound, upper_bound, n);
        std::cout << "Kinetic Energy / Avg Pressure: " << result << " J / Pa" << std::endl << std::endl;
    }
    return 0;
}
