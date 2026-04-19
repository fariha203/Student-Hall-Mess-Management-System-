#include "mess_system.h"

double calculate_monthly_bill(const char *roll_no) {
    Student *s = get_student(roll_no);
    if (!s) {
        printf("Student not found.\n");
        return 0.0;
    }

    double total = 0.0;

    for (int d = 0; d < MAX_DAYS; d++) {
        int val = s->meals_consumed[d];
        if (val & MEAL_BREAKFAST) total += BREAKFAST_PRICE;
        if (val & MEAL_LUNCH)     total += LUNCH_PRICE;
        if (val & MEAL_DINNER)    total += DINNER_PRICE;
    }

    double rebate = generate_rebate(roll_no);
    total -= rebate;
    if (total < 0) total = 0;

    return total;
}


double generate_rebate(const char *roll_no) {
    Student *s = get_student(roll_no);
    if (!s) return 0.0;

    int zero_days = 0;
    for (int d = 0; d < MAX_DAYS; d++) {
        if (s->meals_consumed[d] == 0) {
            zero_days++;
        }
    }

    if (zero_days >= 5) {
        return LUNCH_PRICE;
    }
    return 0.0;
}

void deduct_balance(const char *roll_no, double amount) {
    Student *s = get_student(roll_no);
    if (!s) {
        printf("Student not found.\n");
        return;
    }

    if (s->current_balance >= amount) {
        s->current_balance -= amount;
        printf("Amount deducted. New balance: %.2lf\n", s->current_balance);
    } else {
        double due = amount - s->current_balance;
        s->current_balance = 0.0;
        printf("Not enough balance. Remaining due: %.2lf\n", due);
    }
}

void show_bill(const char *roll_no) {
    Student *s = get_student(roll_no);
    if (!s) {
        printf("Student not found.\n");
        return;
    }

    double total_before = 0.0;
    for (int d = 0; d < MAX_DAYS; d++) {
        int val = s->meals_consumed[d];
        if (val & MEAL_BREAKFAST) total_before += BREAKFAST_PRICE;
        if (val & MEAL_LUNCH)     total_before += LUNCH_PRICE;
        if (val & MEAL_DINNER)    total_before += DINNER_PRICE;
    }

    double rebate = generate_rebate(roll_no);
    double total = total_before - rebate;
    if (total < 0) total = 0;

    printf("\n--- Monthly Bill ---\n");
    printf("Roll           : %s\n", s->roll_no);
    printf("Name           : %s\n", s->name);
    printf("Before Rebate  : %.2lf\n", total_before);
    printf("Rebate         : %.2lf\n", rebate);
    printf("Payable Amount : %.2lf\n", total);
    printf("---------------------\n");

    deduct_balance(roll_no, total);
}
