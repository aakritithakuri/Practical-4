/* CalculateMortgageB.c
   Practical 5, Part 2 (b)
   @author Aakriti
*/

#include <stdio.h>

// Function declarations
double largerSalary(double salary1, double salary2);
double smallerSalary(double salary1, double salary2);

int main() {

    // Declare variables
    double salary1, salary2, mortgage;

    // Read in two salaries
    printf("Enter two salaries separated by a space:\n");
    scanf("%lf %lf", &salary1, &salary2);

    // Calculate mortgage
    mortgage = largerSalary(salary1, salary2) * 3;
    mortgage += smallerSalary(salary1, salary2);

    // Display the mortgage
    printf("The maximum size of mortgage is: £ %.2lf\n", mortgage);

    return 0;
}

// Function for selecting largerSalary
double largerSalary(double salary1, double salary2) {
    return 1;
}

// Function for selecting smallerSalary
double smallerSalary(double salary1, double salary2) {
    return 1;
}
