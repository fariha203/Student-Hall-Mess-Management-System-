#ifndef MESS_SYSTEM_H
#define MESS_SYSTEM_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


#define MAX_STUDENTS 100
#define MAX_NAME_LEN 50
#define MAX_ROLL_LEN 15
#define MAX_DAYS     30


#define MEAL_BREAKFAST 1  
#define MEAL_LUNCH     2  
#define MEAL_DINNER    4  

//Meal prices
#define BREAKFAST_PRICE 30.0
#define LUNCH_PRICE     50.0
#define DINNER_PRICE    40.0

//File names
#define STUDENT_FILE  "students.dat"
#define MEAL_LOG_FILE "meal_log.txt"
#define MENU_FILE     "menu.txt"


typedef struct {
    char roll_no[MAX_ROLL_LEN];
    char name[MAX_NAME_LEN];
    int  room_number;
    double current_balance;
    int meals_consumed[MAX_DAYS]; 
    char password[20];            
} Student;

// Mess menu
typedef struct {
    char breakfast[100];
    char lunch[100];
    char dinner[100];
} MessMenu;


extern Student students[MAX_STUDENTS];
extern int student_count; 

extern MessMenu mess_menu;


// (student.c)

void init_students();
int  find_student_index(const char *roll_no);
Student* get_student(const char *roll_no);
void register_student();               
void view_profile(const char *roll_no);
void update_room_number(const char *roll_no);
void list_students();


//(auth.c)

int login(char *role_out, char *roll_out, int roll_size);


// (meal.c)

void load_menu();
void save_menu();
void edit_menu();                     
void display_menu();
void book_meal(const char *roll_no);
void cancel_meal(const char *roll_no); 
void check_meal_status(const char *roll_no);

// (billing.c)

double calculate_monthly_bill(const char *roll_no);
double generate_rebate(const char *roll_no);
void   deduct_balance(const char *roll_no, double amount);
void   show_bill(const char *roll_no);


// (file_handler.c)

void load_students();
void save_students();
void save_meal_log();

#endif
