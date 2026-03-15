/* CalculateMortgageC.c
   Practical 4, Part 1 (c)
   Mortgage calculation with fully implemented helper functions.
   @author Your Name */

#include <stdio.h>

/* ── Function declarations ── */
double largerSalary(double salary1, double salary2);
double smallerSalary(double salary1, double salary2);

int main(void)
{
    double salary1, salary2, mortgage;

    printf("Enter two salaries separated by a space:\n");

    if (scanf("%lf %lf", &salary1, &salary2) != 2) {
        printf("Error: Invalid input. Please enter two numeric salaries.\n");
        return 1;
    }

    /* Calculate mortgage using the implemented functions */
    mortgage  = largerSalary(salary1, salary2) * 3;
    mortgage += smallerSalary(salary1, salary2);

    printf("The maximum size of mortgage is: £ %.2lf\n", mortgage);

    return 0;
}

/* ── Function definitions ── */

/* Returns the larger of two salary values */
double largerSalary(double salary1, double salary2)
{
    if (salary1 > salary2)
        return salary1;
    else
        return salary2;
}

/* Returns the smaller of two salary values */
double smallerSalary(double salary1, double salary2)
{
    if (salary1 > salary2)
        return salary2;
    else
        return salary1;
}