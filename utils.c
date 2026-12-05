#include "ems.h"

struct Employee emp[100];
int count = 0;

struct Attendance att[MAX_ATT];
int attCount = 0;

#ifndef _WIN32
int getch(void) {
    struct termios oldattr, newattr;
    int ch;
    tcgetattr(STDIN_FILENO, &oldattr);
    newattr = oldattr;
    newattr.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newattr);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldattr);
    return ch;
}
#endif

void getPassword(char *pass, int maxLen) {
    int i = 0;
    char ch;
    while (1) {
        ch = getch();
        if (ch == '\r' || ch == '\n') {
            pass[i] = '\0';
            printf("\n");
            break;
        } else if (ch == '\b' || ch == 127) {
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        } else if (i < maxLen - 1 && ch >= 32 && ch <= 126) {
            pass[i++] = ch;
            printf("*");
        }
    }
}

void loadFile(void) {
    FILE *fp = fopen(CSV_FILE, "r");
    if (fp == NULL) return;

    char line[512];
    if (fgets(line, sizeof(line), fp) == NULL) {
        fclose(fp);
        return;
    }

    count = 0;
    float total_pay;
    while (fgets(line, sizeof(line), fp) != NULL && count < 100) {
        if (sscanf(line, "\"%19[^\"]\",\"%29[^\"]\",\"%49[^\"]\",\"%49[^\"]\",\"%99[^\"]\",\"%19[^\"]\",%f,%f,%f",
                   emp[count].id, emp[count].password, emp[count].name,
                   emp[count].designation, emp[count].address, emp[count].phone,
                   &emp[count].salary, &emp[count].bonus, &total_pay) >= 8) {
            count++;
        }
    }
    fclose(fp);
}

void saveFile(void) {
    FILE *fp = fopen(CSV_FILE, "w");
    if (fp == NULL) {
        printf("[ERROR] Could not save to %s!\n", CSV_FILE);
        return;
    }

    fprintf(fp, "ID,Password,Name,Designation,Address,Phone,Base_Salary,Bonus,Total_Salary\n");

    for (int i = 0; i < count; i++) {
        fprintf(fp, "\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",%.2f,%.2f,%.2f\n",
                emp[i].id, emp[i].password, emp[i].name,
                emp[i].designation, emp[i].address, emp[i].phone,
                emp[i].salary, emp[i].bonus, emp[i].salary + emp[i].bonus);
    }
    fclose(fp);
}

void loadAttendance(void) {
    FILE *fp = fopen(ATT_FILE, "r");
    if (fp == NULL) return;

    char line[256];
    if (fgets(line, sizeof(line), fp) == NULL) {
        fclose(fp);
        return;
    }

    attCount = 0;
    while (fgets(line, sizeof(line), fp) != NULL && attCount < MAX_ATT) {
        if (sscanf(line, "%19[^,],%10[^,],%8[^,],%8[^\n]",
                   att[attCount].id, att[attCount].date,
                   att[attCount].checkIn, att[attCount].checkOut) == 4) {
            attCount++;
        }
    }
    fclose(fp);
}

void saveAttendance(void) {
    FILE *fp = fopen(ATT_FILE, "w");
    if (fp == NULL) {
        printf("[ERROR] Could not save to %s!\n", ATT_FILE);
        return;
    }

    fprintf(fp, "ID,Date,Check_In,Check_Out\n");
    for (int i = 0; i < attCount; i++) {
        fprintf(fp, "%s,%s,%s,%s\n",
                att[i].id, att[i].date, att[i].checkIn, att[i].checkOut);
    }
    fclose(fp);
}

void getToday(char *date) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(date, 11, "%Y-%m-%d", tm_info);
}

void getNow(char *timeStr) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(timeStr, 9, "%H:%M:%S", tm_info);
}

int findTodayRecord(const char *id, const char *date) {
    for (int i = 0; i < attCount; i++) {
        if (strcmp(att[i].id, id) == 0 && strcmp(att[i].date, date) == 0)
            return i;
    }
    return -1;
}

float calcHours(const char *in, const char *out) {
    if (out[0] == '-') return 0.0f;
    int h1, m1, s1, h2, m2, s2;
    if (sscanf(in, "%d:%d:%d", &h1, &m1, &s1) != 3) return 0.0f;
    if (sscanf(out, "%d:%d:%d", &h2, &m2, &s2) != 3) return 0.0f;
    int diff = (h2 * 3600 + m2 * 60 + s2) - (h1 * 3600 + m1 * 60 + s1);
    if (diff < 0) diff = 0;
    return diff / 3600.0f;
}

const char *getEmployeeName(const char *id) {
    for (int i = 0; i < count; i++) {
        if (strcmp(emp[i].id, id) == 0) return emp[i].name;
    }
    return "Unknown";
}

void selectDesignation(char *dest) {
    int ch;
    printf("\nSelect Designation:\n");
    printf("1. Software Engineer\n");
    printf("2. Senior Developer\n");
    printf("3. HR Manager\n");
    printf("4. Project Manager\n");
    printf("5. QA Engineer\n");
    printf("6. IT Support Specialist\n");
    printf("Enter choice (1-6): ");
    scanf("%d", &ch);

    switch (ch) {
        case 1: strcpy(dest, "Software Engineer"); break;
        case 2: strcpy(dest, "Senior Developer"); break;
        case 3: strcpy(dest, "HR Manager"); break;
        case 4: strcpy(dest, "Project Manager"); break;
        case 5: strcpy(dest, "QA Engineer"); break;
        case 6: strcpy(dest, "IT Support Specialist"); break;
        default:
            printf("[INFO] Invalid choice, set to 'General Staff'.\n");
            strcpy(dest, "General Staff");
    }
}