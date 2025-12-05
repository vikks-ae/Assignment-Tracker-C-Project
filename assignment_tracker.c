#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS 50
#define MAX_ASSIGN 50

// student structure
typedef struct {
    int id;
    char name[50];
} Student;

// assignment structure
typedef struct {
    int id;
    char title[50];
    int submittedBy[MAX_STUDENTS];  // 1 = submitted, 0 = not
} Assignment;

Student students[MAX_STUDENTS];
Assignment assignments[MAX_ASSIGN];
int studentCount = 0;
int assignmentCount = 0;

void addStudent() {
    int numStudents;
    
    printf("How many students do you want to add? ");
    scanf("%d", &numStudents);
    
    if(numStudents <= 0) {
        printf("Invalid count!\n");
        return;
    }
    
    if(studentCount + numStudents > MAX_STUDENTS) {
        printf("Can only add %d more students (max limit: %d)\n", 
            MAX_STUDENTS - studentCount, MAX_STUDENTS);
        return;
    }
    
    getchar(); // consume leftover newline from scanf
    
    for(int i = 0; i < numStudents; i++) {
        printf("\nEnter student name %d: ", i + 1);
        fgets(students[studentCount].name, 50, stdin);
        students[studentCount].name[strcspn(students[studentCount].name, "\n")] = 0;
        students[studentCount].id = studentCount + 1;
        
        printf("Student added! ID = %d\n", students[studentCount].id);
        studentCount++;
    }
    
    printf("\nTotal students added: %d\n", numStudents);
}

void addAssignment() {
    if(assignmentCount >= MAX_ASSIGN) return;

    printf("Enter assignment title: ");
    getchar();
    fgets(assignments[assignmentCount].title, 50, stdin);
    assignments[assignmentCount].title[strcspn(assignments[assignmentCount].title, "\n")] = 0;
    assignments[assignmentCount].id = assignmentCount + 1;

    // initially nobody submitted
    for(int i = 0; i < studentCount; i++)
        assignments[assignmentCount].submittedBy[i] = 0;

    printf("Assignment added! ID = %d\n", assignments[assignmentCount].id);
    assignmentCount++;
}

void markSubmission() {
    int aid;

    // Display all assignments
    if(assignmentCount == 0) {
        printf("No assignments available!\n");
        return;
    }

    printf("\n===== ASSIGNMENTS =====\n");
    for(int i = 0; i < assignmentCount; i++) {
        printf("  ID: %d | Title: %s\n", assignments[i].id, assignments[i].title);
    }

    printf("\nEnter assignment ID: ");
    scanf("%d", &aid);

    if(aid < 1 || aid > assignmentCount) {
        printf("Invalid assignment ID!\n");
        return;
    }

    // Display all students
    if(studentCount == 0) {
        printf("No students available!\n");
        return;
    }

    printf("\n===== STUDENTS =====\n");
    for(int i = 0; i < studentCount; i++) {
        printf("  ID: %d | Name: %s\n", students[i].id, students[i].name);
    }

    // Allow marking multiple submissions
    printf("\nEnter student IDs to mark as submitted (space-separated, press Enter when done):\n");
    printf("Example: 1 2 3\n");
    printf("Enter student IDs: ");
    getchar(); // consume leftover newline from scanf

    char line[200];
    fgets(line, sizeof(line), stdin);

    int sid;
    int count = 0;
    char *ptr = line;

    while(sscanf(ptr, "%d", &sid) == 1) {
        if(sid < 1 || sid > studentCount) {
            printf("Invalid student ID: %d (skipped)\n", sid);
        } else {
            assignments[aid - 1].submittedBy[sid - 1] = 1;
            printf("  Student %d (%s) marked as submitted for assignment %d\n",
                sid, students[sid - 1].name, aid);
            count++;
        }

        // Move to next number in the line
        while(*ptr && !isspace(*ptr)) ptr++;
        while(*ptr && isspace(*ptr)) ptr++;
        if(!*ptr) break;
    }

    if(count > 0) {
        printf("\nTotal marked as submitted: %d\n", count);
    } else {
        printf("No valid student IDs entered.\n");
    }
}

void showPending() {
    int aid;
    printf("Enter assignment ID to check pending: ");
    scanf("%d", &aid);

    if(aid < 1 || aid > assignmentCount) {
        printf("Invalid assignment ID!\n");
        return;
    }

    printf("\nStudents who have NOT submitted '%s':\n",
        assignments[aid - 1].title);

    int anyPending = 0;
    for(int i = 0; i < studentCount; i++) {
        if(assignments[aid - 1].submittedBy[i] == 0) {
            printf("  %d. %s\n", students[i].id, students[i].name);
            anyPending = 1;
        }
    }

    if(!anyPending) 
        printf("Everyone submitted!\n");
}

int main() {
    int choice;

    while(1) {
        printf("\n===== SIMPLE ASSIGNMENT TRACKER =====\n");
        printf("1. Add Student\n");
        printf("2. Add Assignment\n");
        printf("3. Mark Submission\n");
        printf("4. Show Pending Submissions\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addStudent(); break;
            case 2: addAssignment(); break;
            case 3: markSubmission(); break;
            case 4: showPending(); break;
            case 0: return 0;
            default: printf("Invalid choice!\n");
        }
    }
}


