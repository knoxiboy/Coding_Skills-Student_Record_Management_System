#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define STUDENT_FILE "students.txt"
#define CREDENTIAL_FILE "Credentials.txt"
#define MAX_LINE 512
#define MAX_NAME 200
#define MAX_USER 50
#define MAX_ROLE 16
#define MAX_ATTEMPTS 3

/* globals */
char currentRole[MAX_ROLE];
char currentUser[MAX_USER];

/* prototypes */
int loginSystem(void);
void mainMenu(void);
void adminMenu(void);
void userMenu(void);
void staffMenu(void);
void guestMenu(void);

/* student CRUD prototypes */
void addStudent(void);
void displayStudents(void);
void searchStudent(void);
void searchStudentByRoll(void);
void searchStudentByName(void);
void updateStudent(void);
void deleteStudent(void);

void flush_stdin(void);
int rollExists(int roll);
void str_to_lower(const char *src, char *dst, size_t dstlen);

int main(void) {
    if (loginSystem()) {
        mainMenu();
    } else {
        printf("\nAccess Denied. Exiting...\n");
    }
    return 0;
}

/* Utility: flush stdin leftover */
void flush_stdin(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

/* lowercase copy helper */
void str_to_lower(const char *src, char *dst, size_t dstlen) {
    size_t i;
    for (i = 0; i + 1 < dstlen && src[i] != '\0'; ++i) {
        dst[i] = (char)tolower((unsigned char)src[i]);
    }
    dst[i] = '\0';
}

/* check if roll already exists in student file */
int rollExists(int roll) {
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) return 0; /* file doesn't exist yet -> no roll */

    char line[MAX_LINE];
    int r;
    char name[MAX_NAME];
    float m;
    while (fgets(line, sizeof(line), fp)) {
        /* format: roll|name|marks\n */
        if (sscanf(line, "%d|%199[^|]|%f", &r, name, &m) == 3) {
            if (r == roll) {
                fclose(fp);
                return 1;
            }
        }
    }
    fclose(fp);
    return 0;
}

/* Login system: allow up to MAX_ATTEMPTS attempts */
int loginSystem(void) {
    char username[MAX_USER], password[128];
    char fileUser[MAX_USER], filePass[128], fileRole[MAX_ROLE];
    int found = 0;
    int attempts = 0;

    while (attempts < MAX_ATTEMPTS && !found) {
        printf("===== Login =====\n");
        printf("Username: ");
        if (scanf("%49s", username) != 1) return 0;
        printf("Password: ");
        if (scanf("%127s", password) != 1) return 0;
        flush_stdin();

        FILE *fp = fopen(CREDENTIAL_FILE, "r");
        if (!fp) {
            printf("Error: %s not found! Create it with username password ROLE entries.\n", CREDENTIAL_FILE);
            return 0;
        }

        /* search credentials file */
        found = 0;
        while (fscanf(fp, "%49s %127s %15s", fileUser, filePass, fileRole) == 3) {
            if (strcmp(username, fileUser) == 0 && strcmp(password, filePass) == 0) {
                strncpy(currentRole, fileRole, sizeof(currentRole)-1);
                currentRole[sizeof(currentRole)-1] = '\0';
                strncpy(currentUser, fileUser, sizeof(currentUser)-1);
                currentUser[sizeof(currentUser)-1] = '\0';
                found = 1;
                break;
            }
        }
        fclose(fp);

        attempts++;
        if (!found) {
            if (attempts < MAX_ATTEMPTS) {
                printf("Invalid username or password. Attempts left: %d\n", MAX_ATTEMPTS - attempts);
            } else {
                printf("Invalid username or password. No attempts left.\n");
            }
        } else {
            printf("\nLogin successful!\n");
            printf("Logged in user : %s\n", currentUser);
            printf("Role           : %s\n", currentRole);
            return 1;
        }
    }

    return 0;
}

/* route to menus based on role */
void mainMenu(void) {
    if (strcmp(currentRole, "ADMIN") == 0) {
        adminMenu();
    } else if (strcmp(currentRole, "USER") == 0) {
        userMenu();
    } else if (strcmp(currentRole, "STAFF") == 0) {
        staffMenu();
    } else {
        guestMenu();
    }
}

/* ADMIN: full permissions */
void adminMenu(void) {
    int choice;
    do {
        printf("\n===== ADMIN MENU =====\n");
        printf("1. Add New Student\n");
        printf("2. Display All Records\n");
        printf("3. Search Record (by roll or name)\n");
        printf("4. Update Student Details\n");
        printf("5. Delete Student Record\n");
        printf("6. Logout\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) { flush_stdin(); choice = -1; } else flush_stdin();

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: printf("Logging out...\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 6);
}

/* USER: view & search */
void userMenu(void) {
    int choice;
    do {
        printf("\n===== USER MENU =====\n");
        printf("1. Display All Records\n");
        printf("2. Search Record (by roll or name)\n");
        printf("3. Logout\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) { flush_stdin(); choice = -1; } else flush_stdin();

        switch (choice) {
            case 1: displayStudents(); break;
            case 2: searchStudent(); break;
            case 3: printf("Logging out...\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 3);
}

/* STAFF: add, display, search, update */
void staffMenu(void) {
    int choice;
    do {
        printf("\n===== STAFF MENU =====\n");
        printf("1. Add New Student\n");
        printf("2. Display All Records\n");
        printf("3. Search Record (by roll or name)\n");
        printf("4. Update Student Details\n");
        printf("5. Logout\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) { flush_stdin(); choice = -1; } else flush_stdin();

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: printf("Logging out...\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 5);
}

/* GUEST: limited view */
void guestMenu(void) {
    int choice;
    do {
        printf("\n===== GUEST MENU =====\n");
        printf("1. View public info (first 5 students)\n");
        printf("2. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) { flush_stdin(); choice = -1; } else flush_stdin();

        switch (choice) {
            case 1: {
                FILE *fp = fopen(STUDENT_FILE, "r");
                if (!fp) {
                    printf("No student data available.\n");
                    break;
                }
                char line[MAX_LINE];
                int count = 0;
                while (count < 5 && fgets(line, sizeof(line), fp)) {
                    int r; char name[MAX_NAME]; float m;
                    if (sscanf(line, "%d|%199[^|]|%f", &r, name, &m) == 3) {
                        printf("Roll: %d  Name: %s  Marks: %.2f\n", r, name, m);
                        count++;
                    }
                }
                if (count == 0) printf("No student data available.\n");
                fclose(fp);
                break;
            }
            case 2: printf("Exiting...\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 2);
}

/* Add student (name can contain spaces) */
void addStudent(void) {
    int roll;
    char name[MAX_NAME];
    float marks;

    printf("\n--- Add Student ---\n");
    printf("Enter roll (integer): ");
    if (scanf("%d", &roll) != 1) { printf("Invalid roll.\n"); flush_stdin(); return; }
    flush_stdin();

    if (rollExists(roll)) {
        printf("Roll %d already exists. Cannot add duplicate.\n", roll);
        return;
    }

    printf("Enter full name (can include spaces): ");
    if (!fgets(name, sizeof(name), stdin)) { printf("Error reading name.\n"); return; }
    /* trim newline */
    size_t ln = strlen(name);
    if (ln && name[ln-1] == '\n') name[ln-1] = '\0';

    printf("Enter marks (float): ");
    if (scanf("%f", &marks) != 1) { printf("Invalid marks.\n"); flush_stdin(); return; }
    flush_stdin();

    FILE *fp = fopen(STUDENT_FILE, "a");
    if (!fp) {
        printf("Error opening %s for writing.\n", STUDENT_FILE);
        return;
    }
    /* store as roll|name|marks\n so that names with spaces are preserved */
    fprintf(fp, "%d|%s|%.2f\n", roll, name, marks);
    fclose(fp);
    printf("Student added successfully.\n");
}

/* Display all students */
void displayStudents(void) {
    printf("\n--- Student List ---\n");
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("No student data available.\n");
        return;
    }
    char line[MAX_LINE];
    int count = 0;
    while (fgets(line, sizeof(line), fp)) {
        int r; char name[MAX_NAME]; float m;
        if (sscanf(line, "%d|%199[^|]|%f", &r, name, &m) == 3) {
            printf("Roll: %d  Name: %s  Marks: %.2f\n", r, name, m);
            count++;
        }
    }
    if (count == 0) printf("No student records found.\n");
    fclose(fp);
}

/* choose search mode */
void searchStudent(void) {
    int ch;
    do {
        printf("\n--- Search Student ---\n");
        printf("1. Search by Roll\n");
        printf("2. Search by Name (substring, case-insensitive)\n");
        printf("3. Back\n");
        printf("Enter choice: ");
        if (scanf("%d", &ch) != 1) { flush_stdin(); ch = -1; } else flush_stdin();

        switch (ch) {
            case 1: searchStudentByRoll(); break;
            case 2: searchStudentByName(); break;
            case 3: break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (ch != 3);
}

/* Search by roll */
void searchStudentByRoll(void) {
    int roll;
    printf("Enter roll to search: ");
    if (scanf("%d", &roll) != 1) { printf("Invalid roll.\n"); flush_stdin(); return; }
    flush_stdin();

    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) { printf("No student data available.\n"); return; }

    char line[MAX_LINE];
    int r; char name[MAX_NAME]; float m;
    int found = 0;
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d|%199[^|]|%f", &r, name, &m) == 3) {
            if (r == roll) {
                printf("Found -> Roll: %d  Name: %s  Marks: %.2f\n", r, name, m);
                found = 1;
                break;
            }
        }
    }
    if (!found) printf("Student with roll %d not found.\n", roll);
    fclose(fp);
}

/* Search by name substring (case-insensitive) */
void searchStudentByName(void) {
    char query[MAX_NAME];
    printf("Enter name or substring to search: ");
    if (!fgets(query, sizeof(query), stdin)) { printf("Error reading input.\n"); return; }
    size_t ln = strlen(query); if (ln && query[ln-1] == '\n') query[ln-1] = '\0';
    if (query[0] == '\0') { printf("Empty query.\n"); return; }

    char qlow[MAX_NAME];
    str_to_lower(query, qlow, sizeof(qlow));

    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) { printf("No student data available.\n"); return; }

    char line[MAX_LINE];
    int r; char name[MAX_NAME]; float m;
    int found = 0;
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d|%199[^|]|%f", &r, name, &m) == 3) {
            char nlow[MAX_NAME];
            str_to_lower(name, nlow, sizeof(nlow));
            if (strstr(nlow, qlow) != NULL) {
                printf("Roll: %d  Name: %s  Marks: %.2f\n", r, name, m);
                found = 1;
            }
        }
    }
    if (!found) printf("No records match \"%s\"\n", query);
    fclose(fp);
}

/* Update student by roll (replace name and/or marks) */
void updateStudent(void) {
    int roll;
    printf("\n--- Update Student ---\n");
   
    printf("Enter roll to update: ");
    
    if (scanf("%d", &roll) != 1) { printf("Invalid roll.\n"); flush_stdin(); return; }
    flush_stdin();

    if (!rollExists(roll)) {
        printf("Roll %d not found.\n", roll);
        return;
    }


    char newName[MAX_NAME];
    float newMarks;
    printf("Enter new full name (leave blank to keep unchanged): ");
    if (!fgets(newName, sizeof(newName), stdin)) { printf("Error reading name.\n"); return; }
    size_t ln = strlen(newName); if (ln && newName[ln-1] == '\n') newName[ln-1] = '\0';

    printf("Enter new marks (or type -1 to keep unchanged): ");
    if (scanf("%f", &newMarks) != 1) { printf("Invalid marks.\n"); flush_stdin(); return; }
    flush_stdin();

    FILE *fp = fopen(STUDENT_FILE, "r");
    FILE *tmp = fopen("tmp.txt", "w");
    if (!fp || !tmp) {
        printf("Error opening files.\n");
        if (fp) fclose(fp);
        if (tmp) fclose(tmp);
        return;
    }

    char line[MAX_LINE];
    int r; char name[MAX_NAME]; float m;
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d|%199[^|]|%f", &r, name, &m) == 3) {
            if (r == roll) {
                /* decide new values */
                const char *outName = (newName[0] != '\0') ? newName : name;
                float outMarks = (newMarks >= 0.0f) ? newMarks : m;
                fprintf(tmp, "%d|%s|%.2f\n", r, outName, outMarks);
            } else {
                fputs(line, tmp); /* copy as-is */
            }
        } else {
            fputs(line, tmp); /* copy line if parse failed */
        }
    }
    fclose(fp);
    fclose(tmp);

    if (remove(STUDENT_FILE) != 0) {
        /* not fatal; continue */
    }
    if (rename("tmp.txt", STUDENT_FILE) != 0) {
        printf("Error: couldn't rename temp file.\n");
    } else {
        printf("Student updated successfully.\n");
    }
}

/* Delete student by roll */
void deleteStudent(void) {
    int roll;
    printf("\n--- Delete Student ---\n");
    printf("Enter roll to delete: ");
    if (scanf("%d", &roll) != 1) { printf("Invalid roll.\n"); flush_stdin(); return; }
    flush_stdin();
    if (!rollExists(roll)) {
        printf("Roll %d not found.\n", roll);
        return;
    }
    FILE *fp = fopen(STUDENT_FILE, "r");
    FILE *tmp = fopen("tmp.txt", "w");
    if (!fp || !tmp) {
        printf("Error opening files.\n");
        if (fp) fclose(fp);
        if (tmp) fclose(tmp);
        return;
    }
    char line[MAX_LINE];
    int r;
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d|%*[^|]|%*f", &r) == 1) {
            if (r == roll) {    continue;
            }
        }
        fputs(line, tmp); /* copy non-matching or unparsable lines */
    }
    fclose(fp);
    fclose(tmp);
    if (remove(STUDENT_FILE) != 0) {
    }
    if (rename("tmp.txt", STUDENT_FILE) != 0) {
        printf("Error: couldn't rename temp file.\n");
    } else {
        printf("Student deleted successfully.\n");
    }
}