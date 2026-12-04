#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Expense {
    char date[15];
    char category[30];
    float amount;
    char note[50];
};

void addExpense() {
    struct Expense e;
    FILE *fp = fopen("expenses.csv", "a");
    if (fp == NULL) {
        printf("File open karne mein error!\n");
        return;
    }

    printf("\nDate daalein (DD-MM-YYYY): ");
    scanf("%s", e.date);
    printf("Category daalein (Food/Travel/Bills/Other): ");
    scanf("%s", e.category);
    printf("Amount daalein: ");
    scanf("%f", &e.amount);
    printf("Chhota Note (bina space ke, e.g., Lunch_Canteen): ");
    scanf("%s", e.note);

    fprintf(fp, "%s,%s,%.2f,%s\n", e.date, e.category, e.amount, e.note);
    fclose(fp);
    printf("Expense successfully save ho gaya!\n");
}

void viewExpenses() {
    FILE *fp = fopen("expenses.csv", "r");
    if (fp == NULL) {
        printf("\nAbhi tak koi expense record nahi hai.\n");
        return;
    }

    char line[150];
    float total = 0;
    printf("\n--- Aapke Saare Kharche ---\n");
    printf("Date\t\tCategory\tAmount\t\tNote\n");
    printf("----------------------------------------------------------\n");

    while (fgets(line, sizeof(line), fp)) {
        char *date = strtok(line, ",");
        char *category = strtok(NULL, ",");
        char *amountStr = strtok(NULL, ",");
        char *note = strtok(NULL, "\n");

        if (date && category && amountStr && note) {
            float amt = atof(amountStr);
            total += amt;
            printf("%s\t%s\t\t%.2f\t\t%s\n", date, category, amt, note);
        }
    }
    printf("----------------------------------------------------------\n");
    printf("Total Kharcha: Rs. %.2f\n", total);
    fclose(fp);
}

int main() {
    int choice;
    while (1) {
        printf("\n=== Personal Expense Tracker ===\n");
        printf("1. Naya Expense Add Karein\n");
        printf("2. Saare Expenses Dekhein\n");
        printf("3. Exit\n");
        printf("Apna choice chunein: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addExpense(); break;
            case 2: viewExpenses(); break;
            case 3: printf("Dhanyavaad!\n"); exit(0);
            default: printf("Galat choice! Dobara try karein.\n");
        }
    }
    return 0;
}
