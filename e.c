#include <stdio.h>
#include <string.h>
#define MAX 1000

// Structure to store expense details
struct Expense {
    int day;
    int month;
    int year;
    char category[30];
    float amount;
    char description[50];
};

// Function to add expense
void addExpense() {
    struct Expense e;

    FILE *fp = fopen("expenses.txt", "a");

    if (fp == NULL) {
        printf("File cannot be opened!\n");
        return;
    }

    printf("\nEnter date (DD MM YYYY): ");
    scanf("%d %d %d", &e.day, &e.month, &e.year);

    printf("Enter category (Food/Travel/Shopping/Bills): ");
    scanf("%29s", e.category);

    printf("Enter amount: ");
    scanf("%f", &e.amount);

    printf("Enter description (one word): ");
    scanf("%49s", e.description);

    // Save expense into file
    fprintf(fp, "%d %d %d %s %.2f %s\n",
            e.day, e.month, e.year,
            e.category, e.amount, e.description);

    fclose(fp);

    printf("\nExpense added successfully!\n");
}

// Function to display category totals
void categoryTotals() {
    struct Expense e;
    float food = 0, travel = 0;
    float shopping = 0, bills = 0;
    float other = 0;

    FILE *fp = fopen("expenses.txt", "r");

    if (fp == NULL) {
        printf("No expense records found!\n");
        return;
    }

    while (fscanf(fp, "%d %d %d %29s %f %49s",
                  &e.day, &e.month, &e.year,
                  e.category, &e.amount,
                  e.description) == 6) {

        if (strcmp(e.category, "Food") == 0)
            food += e.amount;

        else if (strcmp(e.category, "Travel") == 0)
            travel += e.amount;

        else if (strcmp(e.category, "Shopping") == 0)
            shopping += e.amount;

        else if (strcmp(e.category, "Bills") == 0)
            bills += e.amount;

        else
            other += e.amount;
    }

    fclose(fp);

    printf("\n----- CATEGORY TOTALS -----\n");
    printf("Food     : %.2f\n", food);
    printf("Travel   : %.2f\n", travel);
    printf("Shopping : %.2f\n", shopping);
    printf("Bills    : %.2f\n", bills);
    printf("Other    : %.2f\n", other);
}

// Function to generate monthly report
void monthlyReport() {
    struct Expense e;

    int searchMonth, searchYear;
    float total = 0;

    FILE *fp = fopen("expenses.txt", "r");

    if (fp == NULL) {
        printf("No expense records found!\n");
        return;
    }

    printf("\nEnter month (1-12): ");
    scanf("%d", &searchMonth);

    printf("Enter year: ");
    scanf("%d", &searchYear);

    printf("\n----- MONTHLY REPORT -----\n");

    while (fscanf(fp, "%d %d %d %29s %f %49s",
                  &e.day, &e.month, &e.year,
                  e.category, &e.amount,
                  e.description) == 6) {

        if (e.month == searchMonth &&
            e.year == searchYear) {

            printf("%02d/%02d/%d  %-12s %.2f  %s\n",
                   e.day, e.month, e.year,
                   e.category, e.amount,
                   e.description);

            total += e.amount;
        }
    }

    printf("\nTotal expense for this month: %.2f\n", total);

    fclose(fp);
}

// Main function
int main() {
    int choice;

    do {
        printf("\n===== EXPENSE TRACKER =====\n");
        printf("1. Add Expense\n");
        printf("2. Category-wise Total\n");
        printf("3. Monthly Report\n");
        printf("4. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addExpense();
                break;

            case 2:
                categoryTotals();
                break;

            case 3:
                monthlyReport();
                break;

            case 4:
                printf("Thank you for using Expense Tracker!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 4);

    return 0;
}
