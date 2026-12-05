#include "ems.h"

void checkIn(const char *id) {
    char today[11], now[9];
    getToday(today);
    getNow(now);

    if (findTodayRecord(id, today) != -1) {
        printf("[ERROR] You have already checked in today!\n");
        return;
    }
    if (attCount >= MAX_ATT) {
        printf("[ERROR] Attendance storage is full!\n");
        return;
    }

    strcpy(att[attCount].id, id);
    strcpy(att[attCount].date, today);
    strcpy(att[attCount].checkIn, now);
    strcpy(att[attCount].checkOut, "-");
    attCount++;
    saveAttendance();

    printf("[SUCCESS] Checked in at %s on %s\n", now, today);
}

void checkOut(const char *id) {
    char today[11], now[9];
    getToday(today);
    getNow(now);

    int idx = findTodayRecord(id, today);
    if (idx == -1) {
        printf("[ERROR] You have not checked in today!\n");
        return;
    }
    if (att[idx].checkOut[0] != '-') {
        printf("[ERROR] You have already checked out today at %s!\n", att[idx].checkOut);
        return;
    }

    strcpy(att[idx].checkOut, now);
    saveAttendance();

    printf("[SUCCESS] Checked out at %s\n", now);
    printf("Hours worked today: %.2f\n", calcHours(att[idx].checkIn, att[idx].checkOut));
}

void printAttendance(const char *id, const char *month) {
    int days = 0;
    float totalHours = 0.0f;

    printf("\n%-12s %-10s %-10s %-10s %s\n", "Employee", "Date", "Check-In", "Check-Out", "Hours");
    printf("--------------------------------------------------------\n");

    for (int i = 0; i < attCount; i++) {
        if (strcmp(att[i].id, id) != 0) continue;
        if (strcmp(month, "0") != 0 && strncmp(att[i].date, month, 7) != 0) continue;

        float h = calcHours(att[i].checkIn, att[i].checkOut);
        printf("%-12s %-10s %-10s %-10s %.2f\n",
               att[i].id, att[i].date, att[i].checkIn, att[i].checkOut, h);
        days++;
        totalHours += h;
    }

    if (days == 0) {
        printf("No attendance records found.\n");
    } else {
        printf("--------------------------------------------------------\n");
        printf("Total days present: %d | Total hours: %.2f | Avg/day: %.2f\n",
               days, totalHours, totalHours / days);
    }
}

void viewMyAttendance(const char *id) {
    char month[11];
    printf("Enter month (YYYY-MM, e.g. 2026-12) or 0 for all: ");
    scanf("%10s", month);
    getchar();
    printAttendance(id, month);
}

void adminTodayAttendance(void) {
    if (count == 0) {
        printf("[ERROR] No employees in the system!\n");
        return;
    }

    char today[11];
    getToday(today);
    int present = 0;

    printf("\n--- TODAY'S ATTENDANCE (%s) ---\n", today);
    printf("%-12s %-20s %-10s %-10s %s\n", "ID", "Name", "Check-In", "Check-Out", "Status");
    printf("----------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        int idx = findTodayRecord(emp[i].id, today);
        if (idx != -1) {
            printf("%-12s %-20s %-10s %-10s %s\n", emp[i].id, emp[i].name,
                   att[idx].checkIn, att[idx].checkOut,
                   att[idx].checkOut[0] == '-' ? "Working" : "Done");
            present++;
        } else {
            printf("%-12s %-20s %-10s %-10s %s\n", emp[i].id, emp[i].name, "-", "-", "Absent");
        }
    }
    printf("----------------------------------------------------------------------\n");
    printf("Present: %d | Absent: %d | Total: %d\n", present, count - present, count);
}

void adminEmployeeAttendance(void) {
    char id[20], month[11];
    printf("\nEnter Employee ID: ");
    scanf("%s", id);

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(emp[i].id, id) == 0) { found = 1; break; }
    }
    if (!found) {
        printf("[ERROR] Employee not found!\n");
        return;
    }

    printf("Enter month (YYYY-MM, e.g. 2026-12) or 0 for all: ");
    scanf("%10s", month);

    printf("\nAttendance of %s (%s)\n", getEmployeeName(id), id);
    printAttendance(id, month);
}