#include "ems.h"

void addEmployee(void) {
    printf("\n--- ADD NEW EMPLOYEE ---\n");

    int next_num = 1;
    if (count > 0) {
        int last_num = 0;
        sscanf(emp[count - 1].id, "em-2026-%d", &last_num);
        next_num = last_num + 1;
    }
    sprintf(emp[count].id, "em-2026-%02d", next_num);
    printf("Generated Employee ID: %s\n", emp[count].id);

    printf("Enter Full Name: ");
    scanf(" %[^\n]", emp[count].name);

    selectDesignation(emp[count].designation);

    printf("Enter Address: ");
    scanf(" %[^\n]", emp[count].address);

    printf("Enter Phone Number (Default Password): ");
    scanf("%s", emp[count].phone);

    strcpy(emp[count].password, emp[count].phone);

    printf("Enter Base Salary: ");
    scanf("%f", &emp[count].salary);

    emp[count].bonus = 0.00;
    count++;
    saveFile();

    printf("\n[SUCCESS] Employee Saved to %s!\n", CSV_FILE);
    printf(" -> Assigned ID      : %s\n", emp[count - 1].id);
    printf(" -> Default Password : %s\n", emp[count - 1].password);
}

void searchEmployeeById(void) {
    char id[20];
    printf("\nEnter Employee ID to search (e.g., em-2026-01): ");
    scanf("%s", id);

    for (int i = 0; i < count; i++) {
        if (strcmp(emp[i].id, id) == 0) {
            printf("\n--- EMPLOYEE DETAILS ---\n");
            printf("ID          : %s\n", emp[i].id);
            printf("Name        : %s\n", emp[i].name);
            printf("Designation : %s\n", emp[i].designation);
            printf("Address     : %s\n", emp[i].address);
            printf("Phone Number: %s\n", emp[i].phone);
            printf("Base Salary : $%.2f\n", emp[i].salary);
            printf("Bonus       : $%.2f\n", emp[i].bonus);
            printf("Total Salary: $%.2f\n", emp[i].salary + emp[i].bonus);
            return;
        }
    }
    printf("[ERROR] Employee not found!\n");
}

void changeSalary(void) {
    char id[20];
    printf("\nEnter Employee ID to change salary: ");
    scanf("%s", id);

    for (int i = 0; i < count; i++) {
        if (strcmp(emp[i].id, id) == 0) {
            printf("Current Salary of %s (%s): $%.2f\n", emp[i].name, emp[i].designation, emp[i].salary);
            printf("Enter New Salary: ");
            scanf("%f", &emp[i].salary);
            saveFile();
            printf("[SUCCESS] Salary updated in CSV!\n");
            return;
        }
    }
    printf("[ERROR] Employee not found!\n");
}

void updateInfo(void) {
    char id[20];
    printf("\nEnter Employee ID to update info: ");
    scanf("%s", id);

    for (int i = 0; i < count; i++) {
        if (strcmp(emp[i].id, id) == 0) {
            printf("Current -> Name: %s | Role: %s | Address: %s | Phone: %s\n",
                   emp[i].name, emp[i].designation, emp[i].address, emp[i].phone);
            printf("Enter New Name: ");
            scanf(" %[^\n]", emp[i].name);

            selectDesignation(emp[i].designation);

            printf("Enter New Address: ");
            scanf(" %[^\n]", emp[i].address);
            printf("Enter New Phone Number: ");
            scanf("%s", emp[i].phone);
            saveFile();
            printf("[SUCCESS] Employee info updated in CSV!\n");
            return;
        }
    }
    printf("[ERROR] Employee not found!\n");
}

void giveBonusAll(void) {
    if (count == 0) {
        printf("[ERROR] No employees in the system!\n");
        return;
    }
    float b;
    printf("\nEnter Bonus amount for ALL employees: ");
    scanf("%f", &b);

    for (int i = 0; i < count; i++) {
        emp[i].bonus = b;
    }
    saveFile();
    printf("[SUCCESS] $%.2f bonus given to all %d employees!\n", b, count);
}

void giveBonusById(void) {
    char id[20];
    printf("\nEnter Employee ID to give bonus: ");
    scanf("%s", id);

    for (int i = 0; i < count; i++) {
        if (strcmp(emp[i].id, id) == 0) {
            printf("Employee: %s (Current Bonus: $%.2f)\n", emp[i].name, emp[i].bonus);
            printf("Enter Bonus amount: ");
            scanf("%f", &emp[i].bonus);
            saveFile();
            printf("[SUCCESS] Bonus updated to $%.2f for %s!\n", emp[i].bonus, emp[i].name);
            return;
        }
    }
    printf("[ERROR] Employee not found!\n");
}

void adminPanel(void) {
    char pass[30];
    printf("\n=== ADMIN LOGIN ===\n");
    printf("Enter Admin Password: ");
    getPassword(pass, sizeof(pass));

    if (strcmp(pass, "admin2026") != 0) {
        printf("[ERROR] Wrong Admin Password!\n");
        return;
    }

    int choice;
    while (1) {
        printf("\n=== ADMIN PANEL ===\n");
        printf("1. Add Employee\n");
        printf("2. Search Employee by ID (Details)\n");
        printf("3. Change Employee Salary\n");
        printf("4. Update Name, Designation, Address & Phone\n");
        printf("5. Give Bonus to All Employees\n");
        printf("6. Give Bonus Search by ID\n");
        printf("7. View Today's Attendance (All Employees)\n");
        printf("8. View Employee Attendance (by ID / Month)\n");
        printf("0. Logout to Main Interface\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addEmployee(); break;
            case 2: searchEmployeeById(); break;
            case 3: changeSalary(); break;
            case 4: updateInfo(); break;
            case 5: giveBonusAll(); break;
            case 6: giveBonusById(); break;
            case 7: adminTodayAttendance(); break;
            case 8: adminEmployeeAttendance(); break;
            case 0: printf("Logged out from Admin Panel.\n"); return;
            default: printf("[ERROR] Invalid choice!\n");
        }
    }
}