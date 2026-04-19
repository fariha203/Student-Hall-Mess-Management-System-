#include "mess_system.h"

Student students[MAX_STUDENTS];
int student_count = 0;

void init_students() {
    student_count = 0;
}

int find_student_index(const char *roll_no) {
    for (int i = 0; i < student_count; i++) {
        if (strcmp(students[i].roll_no, roll_no) == 0) {
            return i;
        }
    }
    return -1;
}

Student* get_student(const char *roll_no) {
    int idx = find_student_index(roll_no);
    if (idx == -1) return NULL;
    return &students[idx];
}


void register_student() {
    if (student_count >= MAX_STUDENTS) {
        printf("Student limit reached!\n");
        return;
    }

    Student s;
    printf("Enter roll number (this will be your username): ");
    scanf("%14s", s.roll_no);

    if (find_student_index(s.roll_no) != -1) {
        printf("A student with this roll already exists.\n");
        return;
    }

    printf("Enter name (single word): ");
    scanf("%49s", s.name);

    printf("Enter room number: ");
    scanf("%d", &s.room_number);

    printf("Set password: ");
    scanf("%19s", s.password);

    printf("Enter initial deposit balance: ");
    scanf("%lf", &s.current_balance);

    
    for (int d = 0; d < MAX_DAYS; d++) {
        s.meals_consumed[d] = 0;
    }

    students[student_count++] = s;
    printf("Account created successfully! You can now log in.\n");
}

void view_profile(const char *roll_no) {
    Student *s = get_student(roll_no);
    if (!s) {
        printf("Student not found.\n");
        return;
    }

    printf("\n--- Student Profile ---\n");
    printf("Roll        : %s\n", s->roll_no);
    printf("Name        : %s\n", s->name);
    printf("Room Number : %d\n", s->room_number);
    printf("Balance     : %.2lf\n", s->current_balance);
    printf("------------------------\n");
}

void update_room_number(const char *roll_no) {
    Student *s = get_student(roll_no);
    if (!s) {
        printf("Student not found.\n");
        return;
    }

    int new_room;
    printf("Enter new room number: ");
    scanf("%d", &new_room);
    s->room_number = new_room;
    printf("Room number updated.\n");
}

void list_students() {
    printf("\n--- All Students ---\n");
    if (student_count == 0) {
        printf("No students registered.\n");
        return;
    }

    for (int i = 0; i < student_count; i++) {
        printf("%d. %s (%s), Room: %d, Balance: %.2lf\n",
               i + 1,
               students[i].name,
               students[i].roll_no,
               students[i].room_number,
               students[i].current_balance);
    }
    printf("---------------------\n");
}
