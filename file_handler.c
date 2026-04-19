#include "mess_system.h"

void load_students() {
    FILE *fp = fopen(STUDENT_FILE, "rb");
    if (!fp) {
       
        init_students();
        return;
    }

    fread(&student_count, sizeof(int), 1, fp);
    if (student_count > 0 && student_count <= MAX_STUDENTS) {
        fread(students, sizeof(Student), student_count, fp);
    } else {
        init_students();
    }

    fclose(fp);
}

void save_students() {
    FILE *fp = fopen(STUDENT_FILE, "wb");
    if (!fp) {
        printf("Error opening student file for writing.\n");
        return;
    }

    fwrite(&student_count, sizeof(int), 1, fp);
    if (student_count > 0) {
        fwrite(students, sizeof(Student), student_count, fp);
    }

    fclose(fp);
}


void save_meal_log() {
    FILE *fp = fopen(MEAL_LOG_FILE, "w");
    if (!fp) {
        printf("Error opening meal log file.\n");
        return;
    }

    for (int i = 0; i < student_count; i++) {
        fprintf(fp, "Student %s (%s):\n", students[i].name, students[i].roll_no);
        for (int d = 0; d < MAX_DAYS; d++) {
            fprintf(fp, " Day %2d: %d\n", d + 1, students[i].meals_consumed[d]);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
}
