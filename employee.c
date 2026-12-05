#include "ems.h"

void employeePanel(void) {
    char id[20], pass[30];
    int index = -1;

    printf("\n=== EMPLOYEE LOGIN ===\n");
    printf("Enter Employee ID (e.g., em-2026-01): ");
    scanf("%s", id);
    getchar();

    printf("Enter Password: ");
    getPassword(pass, sizeof(pass));

    for (int i = 0; i < count; i++) {
        if (strcmp(emp[i].id, id) == 0 && strcmp(emp[i].password, pass) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("[ERROR] Invalid ID or Password!\n");
        return;
    }

    int choice;
    while (1) {
        char today[11];
        getToday(today);
        int todayIdx = findTodayRecord(emp[index].id, today);

        printf("\n=== EMPLOYEE PROFILE ===\n");
        printf("ID          : %s\n", emp[index].id);
        printf("Name        : %s\n", emp[index].name);
        printf("Designation : %s\n", emp[index].designation);
        printf("Address     : %s\n", emp[index].address);
        printf("Phone Number: %s\n", emp[index].phone);
        printf("Base Salary : $%.2f\n", emp[index].salary);
        printf("Bonus       : $%.2f\n", emp[index].bonus);
        printf("Total Pay   : $%.2f\n", emp[index].salary + emp[index].bonus);
        printf("Today (%s): ", today);
        if (todayIdx == -1)
            printf("Not checked in\n");
        else if (att[todayIdx].checkOut[0] == '-')
            printf("Checked in at %s\n", att[todayIdx].checkIn);
        else
            printf("In %s | Out %s\n", att[todayIdx].checkIn, att[todayIdx].checkOut);
        printf("------------------------\n");
        printf("1. Change Password\n");
        printf("2. Check-In\n");
        printf("3. Check-Out\n");
        printf("4. View My Attendance\n");
        printf("0. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            char newPass[30];
            printf("Enter New Password: ");
            getPassword(newPass, sizeof(newPass));
            strcpy(emp[index].password, newPass);
            saveFile();
            printf("[SUCCESS] Password changed and updated in CSV!\n");
        } else if (choice == 2) {
            checkIn(emp[index].id);
        } else if (choice == 3) {
            checkOut(emp[index].id);
        } else if (choice == 4) {
            viewMyAttendance(emp[index].id);
        } else if (choice == 0) {
            printf("Logged out from Employee Panel.\n");
            break;
        } else {
            printf("[ERROR] Invalid choice!\n");
        }
    }
}