#include "mess_system.h"

MessMenu mess_menu; 



void load_menu() {
    FILE *fp = fopen(MENU_FILE, "r");
    if (!fp) {
        
        strcpy(mess_menu.breakfast, "Bread, Egg, Tea\n");
        strcpy(mess_menu.lunch,     "Rice, Chicken, Vegetable\n");
        strcpy(mess_menu.dinner,    "Rice, Fish, Dal\n");
        return;
    }
    if (!fgets(mess_menu.breakfast, 100, fp))
        strcpy(mess_menu.breakfast, "Bread, Egg, Tea\n");
    if (!fgets(mess_menu.lunch, 100, fp))
        strcpy(mess_menu.lunch, "Rice, Chicken, Vegetable\n");
    if (!fgets(mess_menu.dinner, 100, fp))
        strcpy(mess_menu.dinner, "Rice, Fish, Dal\n");

    fclose(fp);
}

void save_menu() {
    FILE *fp = fopen(MENU_FILE, "w");
    if (!fp) {
        printf("Error saving menu.\n");
        return;
    }
    fputs(mess_menu.breakfast, fp);
    fputs(mess_menu.lunch, fp);
    fputs(mess_menu.dinner, fp);
    fclose(fp);
}


void edit_menu() {
    printf("\n--- Edit Today's Menu ---\n");
    printf("Enter Breakfast items: ");
    getchar(); 
    fgets(mess_menu.breakfast, 100, stdin);

    printf("Enter Lunch items: ");
    fgets(mess_menu.lunch, 100, stdin);

    printf("Enter Dinner items: ");
    fgets(mess_menu.dinner, 100, stdin);

    save_menu();
    printf("Menu Updated Successfully!\n");
}

void display_menu() {
    printf("\n--- Today's Menu ---\n");
    printf("Breakfast: %s", mess_menu.breakfast);
    printf("Lunch    : %s", mess_menu.lunch);
    printf("Dinner   : %s", mess_menu.dinner);
    printf("--------------------\n");
}

//Meal booking / cancelling 

static int get_day_index() {
    int day;
    printf("Enter day of month (1-30): ");
    scanf("%d", &day);
    if (day < 1 || day > 30) {
        printf("Invalid day. Using day = 1.\n");
        day = 1;
    }
    return day - 1;
}

static int get_meal_bit() {
    int choice;
    printf("Select meal:\n");
    printf("1. Breakfast\n");
    printf("2. Lunch\n");
    printf("3. Dinner\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice == 1) return MEAL_BREAKFAST;
    if (choice == 2) return MEAL_LUNCH;
    return MEAL_DINNER;
}

void book_meal(const char *roll_no) {
    Student *s = get_student(roll_no);
    if (!s) {
        printf("Student not found.\n");
        return;
    }

    display_menu();

    int day_idx = get_day_index();
    int meal_bit = get_meal_bit();

    if (s->meals_consumed[day_idx] & meal_bit) {
        printf("This meal is already booked for that day.\n");
        return;
    }

    s->meals_consumed[day_idx] |= meal_bit; 
    printf("Meal booked successfully.\n");
}

void cancel_meal(const char *roll_no) {
    Student *s = get_student(roll_no);
    if (!s) {
        printf("Student not found.\n");
        return;
    }

    int day_idx = get_day_index();
    int meal_bit = get_meal_bit();

   
    if (meal_bit == MEAL_DINNER) {
        time_t t = time(NULL);
        struct tm *tm_info = localtime(&t);
        int hour = tm_info->tm_hour;
        if (hour >= 16) {
            printf("Cannot cancel dinner after 4 PM.\n");
            return;
        }
    }

    if (!(s->meals_consumed[day_idx] & meal_bit)) {
        printf("This meal is not booked, so cannot cancel.\n");
        return;
    }

    s->meals_consumed[day_idx] &= ~meal_bit; 
    printf("Meal cancelled successfully.\n");
}

void check_meal_status(const char *roll_no) {
    Student *s = get_student(roll_no);
    if (!s) {
        printf("Student not found.\n");
        return;
    }

    int day_idx = get_day_index();
    int val = s->meals_consumed[day_idx];

    printf("\n--- Meal Status (Day %d) ---\n", day_idx + 1);
    printf("Breakfast: %s\n", (val & MEAL_BREAKFAST) ? "Booked" : "Not booked");
    printf("Lunch    : %s\n", (val & MEAL_LUNCH)     ? "Booked" : "Not booked");
    printf("Dinner   : %s\n", (val & MEAL_DINNER)    ? "Booked" : "Not booked");
    printf("----------------------------\n");
}
