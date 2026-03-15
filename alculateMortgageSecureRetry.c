/* CalculateMortgageSecureRetry.c
   Practical 4, Part 2 (b)
   Secure mortgage calculation with input validation AND retry logic.
   Limits the user to MAX_ATTEMPTS tries to prevent DoS / brute-force.
   @author Your Name */

#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

/* ── Constants ── */
#define MIN_SALARY   0.0
#define MAX_SALARY   1000000.0   /* £1,000,000 upper bound */
#define MAX_ATTEMPTS 3           /* Q1: cap retries to prevent DoS */

/* ── Function declarations ── */
double largerSalary(double salary1, double salary2);
double smallerSalary(double salary1, double salary2);
bool   validateSalary(double salary);
bool   readSalaries(double *salary1, double *salary2);
double calculateMortgage(double salary1, double salary2);

int main(void)
{
    double salary1, salary2, mortgage;
    int    attempts  = 0;
    bool   inputValid = false;

    /* Q2 / Q3 — while loop: retry until valid input or attempts used up */
    while (attempts < MAX_ATTEMPTS && !inputValid) {

        printf("Enter two salaries separated by a space:\n");

        /* Try to read two salaries */
        if (!readSalaries(&salary1, &salary2)) {
            attempts++;
            printf("Error: Invalid input format.\n");
            printf("Attempts remaining: %d\n", MAX_ATTEMPTS - attempts);
            continue;   /* Q3: skip to next iteration */
        }

        /* Validate both salaries are within acceptable range */
        if (!validateSalary(salary1) || !validateSalary(salary2)) {
            attempts++;
            printf("Error: Salaries must be between £0 and £1,000,000.\n");
            printf("Attempts remaining: %d\n", MAX_ATTEMPTS - attempts);
            continue;   /* skip to next iteration */
        }

        /* All checks passed */
        inputValid = true;
    }

    /* Q4 — check whether the user exhausted all attempts */
    if (attempts >= MAX_ATTEMPTS) {
        printf("Maximum attempts exceeded. Program terminated.\n");
        return 1;
    }

    /* Q5 — calculate mortgage with overflow protection */
    mortgage = calculateMortgage(salary1, salary2);

    if (mortgage < 0) {
        printf("Error: Calculation failed due to overflow.\n");
        return 1;
    }

    printf("The maximum size of mortgage is: £ %.2lf\n", mortgage);

    return 0;
}

bool readSalaries(double *salary1, double *salary2)
{
    if (salary1 == NULL || salary2 == NULL) {
        return false;
    }

    if (scanf("%lf %lf", salary1, salary2) != 2) {
        while (getchar() != '\n');   /* flush bad characters */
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
    double larger  = largerSalary(salary1, salary2);
    double smaller = smallerSalary(salary1, salary2);
    double mortgage;

    if (larger > ((double)LLONG_MAX / 3.0)) {
        return -1;
    }

    mortgage = larger * 3;

    if (mortgage > ((double)LLONG_MAX - smaller)) {
        return -1;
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