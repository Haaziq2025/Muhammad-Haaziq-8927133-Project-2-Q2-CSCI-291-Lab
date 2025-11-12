#include <stdio.h>                 // This header provides input and output functions.
#include <string.h>                // This header provides string utility functions.
#include <ctype.h>                 // This header provides character case functions.

#define numOfSubjects 2            // This sets the number of subjects per student.
#define numOfStudents 30           // This sets the maximum number of students.

typedef struct {                   // This defines a student record type.
    char FirstName[31];            // This stores the student's first name.
    char LastName[31];             // This stores the student's last name.
    int  StudentID;                // This stores the student ID or -1 for empty.
    float SubjectMarks[numOfSubjects];  // This stores marks or -1 for missing.
    int  AggregateMarks;           // This stores the rounded average or -1.
    char Grade[12];                // This stores the grade text label.
} Student;

Student students[numOfStudents];   // This declares the array of student records.
int usedCount = 0;                 // This counts the number of used rows.


void init_all(void) {              // This resets all rows to empty.
    int i, j;                      // These are loop counters.
    for (i = 0; i < numOfStudents; i++) {                // This iterates all rows.
        students[i].FirstName[0] = '\0';                 // This clears the first name.
        students[i].LastName[0]  = '\0';                 // This clears the last name.
        students[i].StudentID    = -1;                   // This marks the row unused.
        for (j = 0; j < numOfSubjects; j++) students[i].SubjectMarks[j] = -1.0f;  // This clears marks.
        students[i].AggregateMarks = -1;                 // This clears the aggregate.
        strcpy(students[i].Grade, "undefined");          // This sets grade to undefined.
    }
}

int find_index_by_id(int id) {     // This finds the row index by student ID.
    int i;                         // This declares the loop index.
    for (i = 0; i < numOfStudents; i++)                  // This scans all rows.
        if (students[i].StudentID == id) return i;       // This returns the matching index.
    return -1;                                            // This returns -1 if not found.
}

int id_exists_elsewhere(int id, int skip) {              // This checks for duplicate IDs.
    int i;                                               // This declares the loop index.
    for (i = 0; i < numOfStudents; i++) {                // This scans all rows.
        if (i == skip) continue;                         // This skips the current row.
        if (students[i].StudentID == id) return 1;       // This returns 1 if duplicate found.
    }
    return 0;                                            // This returns 0 if unique.
}

int first_free_index(void) {        // This returns the first free row index.
    int i;                          // This declares the loop index.
    for (i = 0; i < numOfStudents; i++)                  // This scans all rows.
        if (students[i].StudentID == -1) return i;       // This returns the first empty row.
    return -1;                                            // This indicates no free row.
}

int equal_ignore_case(const char *a, const char *b) {    // This compares two strings ignoring case.
    int i = 0;                                           // This initializes the character index.
    while (a[i] != '\0' || b[i] != '\0') {               // This continues until both end.
        char ca = (char)tolower((unsigned char)a[i]);    // This lowers the current char of a.
        char cb = (char)tolower((unsigned char)b[i]);    // This lowers the current char of b.
        if (ca != cb) return 0;                          // This returns 0 on mismatch.
        i++;                                             // This advances the index.
    }
    return 1;                                            // This returns 1 if equal.
}

void recompute(int i) {              // This recomputes the aggregate and grade.
    float sum = 0.0f;                // This accumulates the sum of marks.
    int all = 1;                     // This tracks if all marks exist.
    int j;                           // This is the loop index.

    for (j = 0; j < numOfSubjects; j++) {                // This loops through subjects.
        if (students[i].SubjectMarks[j] < 0.0f) all = 0; // This flags a missing mark.
        else sum += students[i].SubjectMarks[j];         // This adds a valid mark.
    }

    if (!all) {                                          // This handles incomplete records.
        students[i].AggregateMarks = -1;                 // This clears the aggregate.
        strcpy(students[i].Grade, "undefined");          // This sets grade undefined.
        return;                                          // This exits early.
    }

    {                                                    // This block computes average and grade.
        int avg = (int)(sum / numOfSubjects + 0.5f);     // This computes the rounded average.
        students[i].AggregateMarks = avg;                // This stores the average.
        if (avg >= 85) strcpy(students[i].Grade, "HD");  // This assigns HD for 85 to 100.
        else if (avg >= 75) strcpy(students[i].Grade, "D");  // This assigns D for 75 to 84.
        else if (avg >= 65) strcpy(students[i].Grade, "C");  // This assigns C for 65 to 74.
        else if (avg >= 50) strcpy(students[i].Grade, "P");  // This assigns P for 50 to 64.
        else strcpy(students[i].Grade, "F");                 // This assigns F for below 50.
    }
}

void print_one(int i) {               // This prints one student record.
    int j;                            // This declares the loop index.
    printf(" Student \n");    // This prints a header line.
    printf("FirstName : %s\n", students[i].FirstName);   // This prints the first name.
    printf("LastName  : %s\n", students[i].LastName);    // This prints the last name.
    printf("StudentID : %d\n", students[i].StudentID);   // This prints the student ID.
    for (j = 0; j < numOfSubjects; j++)                  // This loops through subjects.
        printf("Subject %d : %.2f\n", j + 1, students[i].SubjectMarks[j]); // This prints each mark.
    printf("Aggregate : %d\n", students[i].AggregateMarks); // This prints the aggregate.
    printf("Grade     : %s\n", students[i].Grade);       // This prints the grade text.
}

void enrol(void) {                    // This adds or updates a student.
    int id, idx, j, yes;              // This declares input and loop variables.
    int isNew;                        // This flags a new record.

    if (usedCount >= numOfStudents && first_free_index() == -1) { // This checks if the class is full.
        printf("Class list is full.\n");      // This informs that no slots are available.
        return;                                // This aborts the operation.
    }

    do {                                       // This reads a valid positive ID.
        printf("Enter StudentID (positive integer): ");
    } while (scanf("%d", &id) != 1 || id <= 0); // This repeats until valid.

    idx = find_index_by_id(id);                // This searches for an existing ID.
    isNew = (idx == -1);                       // This sets whether it is new.

    if (isNew) {                               // This handles the new record path.
        idx = first_free_index();              // This finds the first free row.
        if (idx == -1) { printf("No free slot.\n"); return; } // This guards against no slot.
    } else {
        printf("Updating existing student with ID %d.\n", id); // This announces an update.
    }

    printf("Enter First Name (no spaces): ");  // This prompts for first name.
    scanf("%30s", students[idx].FirstName);    // This reads the first name.
    printf("Enter Last  Name (no spaces): ");  // This prompts for last name.
    scanf("%30s", students[idx].LastName);     // This reads the last name.
    students[idx].StudentID = id;              // This writes the student ID.

    for (j = 0; j < numOfSubjects; j++) {      // This iterates over subjects.
        do {                                   // This validates the yes or no choice.
            printf("Input mark for subject %d? (1=yes, 0=no): ", j + 1);
        } while (scanf("%d", &yes) != 1 || (yes != 0 && yes != 1)); // This repeats until valid.
        if (yes == 1) {                        // This handles entering a mark.
            float m;                           // This holds the input mark.
            do {                               // This validates the mark range.
                printf("  Enter mark 0..100: ");
            } while (scanf("%f", &m) != 1 || m < 0.0f || m > 100.0f); // This repeats until valid.
            students[idx].SubjectMarks[j] = m; // This stores the mark.
        } else {
            students[idx].SubjectMarks[j] = -1.0f; // This records a missing mark.
        }
    }

    recompute(idx);                             // This recomputes aggregate and grade.

    if (isNew && usedCount < numOfStudents) usedCount++; // This increments the used count.

    printf("Record saved.\n");                  // This confirms the save.
    print_one(idx);                             // This displays the saved record.
}

void searchUpdate(void) {            // This searches for a student and updates fields.
    int mode, found = -1, i, j, x;   // This declares search and input variables.

    do {                             // This asks how to search.
        printf("Search by 1) StudentID  or  2) LastName: ");
    } while (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)); // This repeats until valid.

    if (mode == 1) {                 // This searches by ID.
        int id;                      // This holds the search ID.
        printf("Enter StudentID: "); // This prompts for the ID.
        if (scanf("%d", &id) == 1) found = find_index_by_id(id); // This finds the index if present.
    } else {                         // This searches by last name.
        char key[31];                // This holds the search last name.
        printf("Enter LastName: ");  // This prompts for the last name.
        scanf("%30s", key);          // This reads the last name.
        for (i = 0; i < numOfStudents; i++) {    // This scans all rows.
            if (students[i].StudentID == -1) continue; // This skips empty rows.
            if (equal_ignore_case(students[i].LastName, key)) { found = i; break; } // This matches case-insensitively.
        }
    }

    if (found == -1) { printf("unfound\n"); return; } // This reports not found and exits.

    print_one(found);                  // This shows the current record.

    printf("Update FirstName? (1=yes,0=no): "); // This asks to update first name.
    if (scanf("%d", &x) == 1 && x == 1) {       // This performs the update if chosen.
        printf("  New FirstName: ");            // This prompts for a new first name.
        scanf("%30s", students[found].FirstName); // This reads the new first name.
    }

    printf("Update LastName? (1=yes,0=no): ");  // This asks to update last name.
    if (scanf("%d", &x) == 1 && x == 1) {       // This performs the update if chosen.
        printf("  New LastName : ");            // This prompts for a new last name.
        scanf("%30s", students[found].LastName); // This reads the new last name.
    }

    printf("Update StudentID? (1=yes,0=no): "); // This asks to update student ID.
    if (scanf("%d", &x) == 1 && x == 1) {       // This proceeds if chosen.
        int newID;                              // This holds the new ID.
        do {                                    // This reads a valid positive ID.
            printf("  New StudentID (positive): ");
        } while (scanf("%d", &newID) != 1 || newID <= 0); // This repeats until valid.
        if (id_exists_elsewhere(newID, found)) { // This prevents duplicate IDs.
            printf("  ERROR: StudentID %d already exists. ID not changed.\n", newID); // This reports a duplicate.
        } else {
            students[found].StudentID = newID;   // This stores the new ID.
        }
    }

    for (j = 0; j < numOfSubjects; j++) {        // This offers to update each mark.
        printf("Update Subject %d mark? (1=yes,0=no): ", j + 1); // This prompts for updating a mark.
        if (scanf("%d", &x) == 1 && x == 1) {    // This proceeds if chosen.
            float m;                              // This holds the new mark.
            do {                                  // This validates the mark range.
                printf("  Enter mark 0..100: ");
            } while (scanf("%f", &m) != 1 || m < 0.0f || m > 100.0f); // This repeats until valid.
            students[found].SubjectMarks[j] = m;  // This stores the new mark.
        }
    }

    recompute(found);              // This recomputes the derived fields.
    printf("After update:\n");     // This labels the updated output.
    print_one(found);              // This prints the updated record.
}

void topStudents(void) {           // This prints students with the highest aggregate.
    int i, maxAgg = -1;            // This tracks the loop index and max aggregate.

    for (i = 0; i < numOfStudents; i++)          // This scans all records.
        if (students[i].AggregateMarks > maxAgg) maxAgg = students[i].AggregateMarks; // This updates the maximum.

    if (maxAgg < 0) {              // This checks if no complete records exist.
        printf("No students with complete marks yet.\n"); // This reports the lack of complete records.
        return;                    // This exits the function.
    }

    printf("Top student(s) with Aggregate = %d:\n", maxAgg); // This prints the top aggregate value.
    for (i = 0; i < numOfStudents; i++)        // This scans again to list toppers.
        if (students[i].AggregateMarks == maxAgg) print_one(i); // This prints each top student.
}

int main(void) {                   // This is the program entry point.
    int choice;                    // This stores the menu selection.
    init_all();                    // This initializes the database.

    while (1) {                    // This runs the menu loop.
        printf("\nMenu\n 1. enrol\n 2. searchUpdate\n 3. topStudents\n 4. Exit\n"); // This prints the menu.
        if (scanf("%d", &choice) != 1) return 0; // This exits on input failure.

        if      (choice == 1) enrol();           // This executes enrol when chosen.
        else if (choice == 2) searchUpdate();    // This executes searchUpdate when chosen.
        else if (choice == 3) topStudents();     // This executes topStudents when chosen.
        else if (choice == 4) break;             // This breaks the loop to exit.
        else printf("Invalid choice.\n");        // This reports an invalid option.
    }
    return 0;                      
}

