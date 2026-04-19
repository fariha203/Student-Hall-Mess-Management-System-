#include "mess_system.h"

void admin_menu();
void student_menu(const char *roll_no);
 
int main() {
    load_students(); 
    load_menu();     

    int choice;
    char role[10];
    char roll[20];

    while (1) {
        printf("\n=== Student Hall Mess Management System ===\n");
        printf("1. Login (Admin or Student)\n");
        printf("2. Create Student Account\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        if (choice == 1) {
            if (login(role, roll, sizeof(roll))) {
                if (strcmp(role, "admin") == 0) {
                    admin_menu();
                } else if (strcmp(role, "student") == 0) {
                    student_menu(roll);
                }
            }
        } else if (choice == 2) {
            register_student();   
            save_students();
        } else if (choice == 3) {
            save_students();
            save_meal_log();
            save_menu();
            printf("Goodbye!\n");
            return 0;
        } else {
            printf("Invalid choice.\n");
        }
    }

    save_students();
    save_meal_log();
    save_menu();
    return 0;
}

void admin_menu() {
    int choice;
    char roll[20];

    while (1) {
        printf("\n--- Admin Menu ---\n");
        printf("1. List Students\n");
        printf("2. View Student Profile\n");
        printf("3. Update Student Room Number\n");
        printf("4. Show Student Monthly Bill\n");
        printf("5. Edit Today's Menu\n");
        printf("6. Save Data\n");
        printf("7. Back to Main Menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                list_students();
                break;
            case 2:
                printf("Enter roll: ");
                scanf("%19s", roll);
                view_profile(roll);
                break;
            case 3:
                printf("Enter roll: ");
                scanf("%19s", roll);
                update_room_number(roll);
                break;
            case 4:
                printf("Enter roll: ");
                scanf("%19s", roll);
                show_bill(roll);
                break;
            case 5:
                edit_menu();
                break;
            case 6:
                save_students();
                save_meal_log();
                save_menu();
                printf("Data saved.\n");
                break;
            case 7:
                return;
            default:
                printf("Invalid choice.\n");
        }
    }
}

void student_menu(const char *roll_no) {
    int choice;

    while (1) {
        printf("\n--- Student Menu (%s) ---\n", roll_no);
        printf("1. View Profile\n");
        printf("2. Display Menu\n");
        printf("3. Book Meal\n");
        printf("4. Cancel Meal\n");
        printf("5. Check Meal Status\n");
        printf("6. Show Monthly Bill\n");
        printf("7. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                view_profile(roll_no);
                break;
            case 2:
                display_menu();
                break;
            case 3:
                book_meal(roll_no);
                break;
            case 4:
                cancel_meal(roll_no);
                break;
            case 5:
                check_meal_status(roll_no);
                break;
            case 6:
                show_bill(roll_no);
                break;
            case 7:
                save_students();
                save_meal_log();
                save_menu();
                return;
            default:
                printf("Invalid choice.\n");
        }
    }
}
