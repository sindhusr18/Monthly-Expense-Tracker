#include <stdio.h>
#include <stdlib.h>

struct Expense {
    char name[50];
    char category[30];
    float amount;
};

void addExpense() {
    struct Expense e;

    FILE *fp = fopen("expenses.txt", "a");

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter expense name: ");
    scanf(" %49[^\n]", e.name);

    printf("Enter category: ");
    scanf(" %29[^\n]", e.category);

    printf("Enter amount: ");
    scanf("%f", &e.amount);

    fprintf(fp, "%s,%s,%.2f\n",
            e.name, e.category, e.amount);

    fclose(fp);

    printf("\nExpense added successfully!\n");
}

void viewExpenses() {
    struct Expense e;

    FILE *fp = fopen("expenses.txt", "r");

    if (fp == NULL) {
        printf("\nNo expenses recorded yet!\n");
        return;
    }

    printf("\n------ EXPENSE HISTORY ------\n");

    while (fscanf(fp, "%49[^,],%29[^,],%f\n",
                  e.name, e.category, &e.amount) == 3) {

        printf("\nName: %s", e.name);
        printf("\nCategory: %s", e.category);
        printf("\nAmount: Rs. %.2f\n", e.amount);
    }

    fclose(fp);
}

void calculateTotal() {
    struct Expense e;
    float total = 0;

    FILE *fp = fopen("expenses.txt", "r");

    if (fp == NULL) {
        printf("\nNo expenses available!\n");
        return;
    }

    while (fscanf(fp, "%49[^,],%29[^,],%f\n",
                  e.name, e.category, &e.amount) == 3) {
        total += e.amount;
    }

    fclose(fp);

    printf("\nTotal Monthly Expenses: Rs. %.2f\n", total);
}

int main() {
    int choice;

    do {
        printf("\n===== MONTHLY EXPENSE TRACKER =====\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Calculate Total Expenses\n");
        printf("4. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                addExpense();
                break;

            case 2:
                viewExpenses();
                break;

            case 3:
                calculateTotal();
                break;

            case 4:
                printf("\nThank you for using Expense Tracker!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 4);

    return 0;
}