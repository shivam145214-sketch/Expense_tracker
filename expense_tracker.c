#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Expense {
    int day;
    int month;
    int year;
    char category[20];
    float amount;
};

void addExpense() {
    FILE *fp;
    struct Expense e;

    fp = fopen("expenses.txt", "ab");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter date (dd mm yyyy): ");
    scanf("%d %d %d", &e.day, &e.month, &e.year);

    printf("Enter category (Food/Travel/Study/etc): ");
    scanf("%s", e.category);

    printf("Enter amount: ");
    scanf("%f", &e.amount);

    fwrite(&e, sizeof(e), 1, fp);
    fclose(fp);

    printf("Expense added successfully!\n");
}

void viewExpenses() {
    FILE *fp;
    struct Expense e;

    fp = fopen("expenses.txt", "rb");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("\n--- Expense Records ---\n");

    while (fread(&e, sizeof(e), 1, fp)) {
        printf("%02d/%02d/%04d | %-10s | Rs %.2f\n",
               e.day, e.month, e.year, e.category, e.amount);
    }

    fclose(fp);
}

void totalSpending() {
    FILE *fp;
    struct Expense e;
    float total = 0;

    fp = fopen("expenses.txt", "rb");
    if (fp == NULL) {
        printf("No data available!\n");
        return;
    }

    while (fread(&e, sizeof(e), 1, fp)) {
        total += e.amount;
    }

    printf("\nTotal Spending: Rs %.2f\n", total);
    fclose(fp);
}

void categoryWise() {
    FILE *fp;
    struct Expense e;

    float food = 0, travel = 0, study = 0, others = 0;

    fp = fopen("expenses.txt", "rb");
    if (fp == NULL) {
        printf("No data available!\n");
        return;
    }

    while (fread(&e, sizeof(e), 1, fp)) {

        if (strcmp(e.category, "Food") == 0)
            food += e.amount;
        else if (strcmp(e.category, "Travel") == 0)
            travel += e.amount;
        else if (strcmp(e.category, "Study") == 0)
            study += e.amount;
        else
            others += e.amount;
    }

    printf("\n--- Category-wise Spending ---\n");
    printf("Food   : Rs %.2f\n", food);
    printf("Travel : Rs %.2f\n", travel);
    printf("Study  : Rs %.2f\n", study);
    printf("Others : Rs %.2f\n", others);

    fclose(fp);
}

int main() {
    int choice;

    while (1) {
        printf("\n====== Expense Tracker ======\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Total Spending\n");
        printf("4. Category-wise Report\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addExpense();
                break;
            case 2:
                viewExpenses();
                break;
            case 3:
                totalSpending();
                break;
            case 4:
                categoryWise();
                break;
            case 5:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}