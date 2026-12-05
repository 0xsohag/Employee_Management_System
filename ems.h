#ifndef EMS_H
#define EMS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
    int getch(void);
#endif

#define CSV_FILE "employees.csv"
#define ATT_FILE "attendance.csv"
#define MAX_ATT  5000

struct Employee {
    char id[20];
    char password[30];
    char name[50];
    char designation[50];
    char address[100];
    char phone[20];
    float salary;
    float bonus;
};

struct Attendance {
    char id[20];
    char date[11];      /* YYYY-MM-DD */
    char checkIn[9];    /* HH:MM:SS   */
    char checkOut[9];   /* HH:MM:SS or "-" if not checked out yet */
};

extern struct Employee emp[100];
extern int count;

extern struct Attendance att[MAX_ATT];
extern int attCount;

/* Helper & File Functions */
void getPassword(char *pass, int maxLen);
void loadFile(void);
void saveFile(void);
void loadAttendance(void);
void saveAttendance(void);
void getToday(char *date);
void getNow(char *timeStr);
int findTodayRecord(const char *id, const char *date);
float calcHours(const char *in, const char *out);
const char *getEmployeeName(const char *id);
void selectDesignation(char *dest);

/* Attendance Actions */
void checkIn(const char *id);
void checkOut(const char *id);
void printAttendance(const char *id, const char *month);
void viewMyAttendance(const char *id);
void adminTodayAttendance(void);
void adminEmployeeAttendance(void);

/* Admin Functions */
void addEmployee(void);
void searchEmployeeById(void);
void changeSalary(void);
void updateInfo(void);
void giveBonusAll(void);
void giveBonusById(void);

/* Panels */
void employeePanel(void);
void adminPanel(void);

#endif /* EMS_H */