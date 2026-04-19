# Student Hall Mess Management System (C Project)

### Overview
This is a modular C-based Mess Management System designed for university halls.  
It helps students manage meal bookings and allows admin to manage student information and the daily food menu.

The system uses **file handling**, **modular programming**, **bit manipulation**, and simple **authentication** making it  suitable.

---

##  Features

###  Student Features
- Create own account (Self-registration)
- Login using roll number and password
- View food menu
- Book meals (Breakfast / Lunch / Dinner)
- Cancel meals  
   Dinner cannot be cancelled after **4:00 PM**
- Check meal status for any day of the month
- View monthly bill with automatic rebate calculation

###  Admin Features
- Login using username: `admin` and password: `1234`
- View list of all students
- View individual student profiles
- Update student room number
- View monthly bill of any student
- Edit Today’s Mess Menu
- Save system data any time

---

##  How Meal System Works
- Each day has a **bitmask** to store booked meals:
  - Breakfast → `1`
  - Lunch → `2`
  - Dinner → `4`

Example:  
If a student books **Breakfast + Dinner**, value = `1 + 4 = 5`

---

##  Data Storage (Persistent)
All data is saved so it remains even after the program exits:

| File Name | Contains |
|----------|----------|
| `students.dat` | Student records (binary format) |
| `menu.txt` | Mess menu for today |
| `meal_log.txt` | Debug log of meals every day |

---

##  Project Structure

