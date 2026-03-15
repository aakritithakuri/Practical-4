/* CalculateMortgageSecure.c
   Practical 4, Part 2 (a)
   Secure mortgage calculation with input validation
   @Aakriti Thakuri*/

#include <stdio.h>
#include <limits.h>    
#include <stdbool.h>

#define MIN_SALARY   0.0
#define MAX_SALARY   1000000.0

/* ── Function declarations ── */
double largerSalary(double salary1, double salary2);
double smallerSalary(double salary1, double salary2);
bool   validateSalary(double salary);
bool   readSalaries(double *salary1, double *salary2);
double calculateMortgage(double salary1, double salary2);

int main(void)
{
    double salary1, salary2, mortgage;

    printf("Enter two salaries separated by a space:\n");

    /* Q2 / Q3 / Q4 — read and validate input via dedicated function */
    if (!readSalaries(&salary1, &salary2)) {
        printf("Error: Invalid input. Program terminated.\n");
        return 1;
    }

    /* Q5 — range validation for both salaries */
    if (!validateSalary(salary1) || !validateSalary(salary2)) {
        printf("Error: Salaries must be between £0 and £1,000,000.\n");
        return 1;
    }

    /* Q6 — calculate with overflow protection */
    mortgage = calculateMortgage(salary1, salary2);

    if (mortgage < 0) {
        printf("Error: Mortgage calculation failed (overflow detected).\n");
        return 1;
    }

    printf("The maximum size of mortgage is: £ %.2lf\n", mortgage);

    return 0;
}

bool readSalaries(double *salary1, double *salary2)
{
    /* Defensive: check for NULL pointers before dereferencing */
    if (salary1 == NULL || salary2 == NULL) {
        return false;
    }

    /* Validate scanf return value — must equal 2 (both values read) */
    if (scanf("%lf %lf", salary1, salary2) != 2) {
        /* Q3 — clear input buffer so bad chars don't affect future reads */
        while (getchar() != '\n');
        return false;
    }

    return true;
}

bool validateSalary(double salary)
{
    if (salary < MIN_SALARY || salary > MAX_SALARY) {
        return false;
    }
    return true;
}

double calculateMortgage(double salary1, double salary2)
{
    double larger   = largerSalary(salary1, salary2);
    double smaller  = smallerSalary(salary1, salary2);
    double mortgage;

    /* Check overflow before multiplying larger by 3 */
    if (larger > ((double)LLONG_MAX / 3.0)) {
        return -1;   /* overflow indicator */
    }

    mortgage = larger * 3;

    /* Check overflow before adding smaller */
    if (mortgage > ((double)LLONG_MAX - smaller)) {
        return -1;   /* overflow indicator */
    }

    mortgage += smaller;

    return mortgage;
}

double largerSalary(double salary1, double salary2)
{
    if (salary1 > salary2)
        return salary1;
    else
        return salary2;
}

double smallerSalary(double salary1, double salary2)
{
    if (salary1 > salary2)
        return salary2;
    else
        return salary1;
}