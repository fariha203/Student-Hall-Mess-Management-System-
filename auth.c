#include "mess_system.h"


#define ADMIN_USER "admin"
#define ADMIN_PASS "1234"


int login(char *role_out, char *roll_out, int roll_size) {
    char username[20], password[20];

    printf("\n--- Login ---\n");
    printf("Username (admin or student roll): ");
    scanf("%19s", username);
    printf("Password: ");
    scanf("%19s", password);

    // Admin
    if (strcmp(username, ADMIN_USER) == 0) {
        if (strcmp(password, ADMIN_PASS) == 0) {
            strcpy(role_out, "admin");
            roll_out[0] = '\0';  
            printf("Admin login successful.\n");
            return 1;
        } else {
            printf("Wrong admin password.\n");
            return 0;
        }
    }

    // Student 
    int idx = find_student_index(username);
    if (idx == -1) {
        printf("No student with this roll number.\n");
        return 0;
    }

    if (strcmp(password, students[idx].password) == 0) {
        strcpy(role_out, "student");
        strncpy(roll_out, username, roll_size - 1);
        roll_out[roll_size - 1] = '\0';
        printf("Student login successful.\n");
        return 1;
    }

    printf("Wrong password.\n");
    return 0;
}
