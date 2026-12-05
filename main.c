#include "ems.h"

int main(void) {
    loadFile();
    loadAttendance();
    int choice;

    while (1) {
        printf("\n======================================\n");
        printf("   EMPLOYEE MANAGEMENT SYSTEM (EMS)   \n");
        printf("======================================\n");
        printf("1. Employee Panel\n");
        printf("2. Admin Panel\n");
        printf("0. Exit\n");
        printf("======================================\n");
        printf("Select Panel: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: employeePanel(); break;
            case 2: adminPanel(); break;
            case 0: printf("Exiting system. Goodbye!\n"); return 0;
            default: printf("[ERROR] Invalid selection! Choose 1, 2 or 0.\n");
        }
    }
    return 0;
}