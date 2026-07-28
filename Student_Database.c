#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int rollNo;
    char name[50];
    int age;
    float marks;
}Student;
void addstudent();
void displaystudent();
void searchstudent();
void deletestudent();

int main(){
    int choice;

    while(1){

    printf("---------STUDENT DATABASE---------\n");
    printf("1. Add Student\n");
    printf("2. Display Students\n");
    printf("3. Search student\n");
    printf("4. Delete student\n");
    printf("5. Exit\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    switch(choice) {
            case 1: addstudent();
            break;
            case 2: displaystudent();
            break;
            case 3: searchstudent();
            break;
            case 4: deletestudent();
            break;
            case 5: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}
void addstudent(){
    Student s;
    FILE *pFile = fopen("students.data", "ab");
    if(pFile == NULL) {
        printf("Error opening file!\n");
        return;
    }
    printf("Enter Roll No: ");
    scanf("%d", &s.rollNo);
    getchar();
    printf("Enter Name: ");
    fgets(s.name,sizeof(s.name),stdin);
    s.name[strcspn(s.name,"\n")] = '\0';
    printf("Enter Age: ");
    scanf("%d", &s.age);
    printf("Enter Marks: ");
    scanf("%f", &s.marks);
    fwrite(&s, sizeof(Student), 1, pFile);
    fclose(pFile);
    printf("\nSuccessfully Student added\n");

}

void displaystudent(){
    Student s;
    FILE *pFile = fopen("students.data", "rb");
    if(pFile == NULL) {
        printf("No Records Found!\n");
        return;
    }
    printf("---------STUDENT RECORDS---------\n");
    while(fread(&s, sizeof(Student), 1, pFile)){
        printf("Roll No: %d | Name: %s | Age: %d | Marks: %.2f\n",
               s.rollNo, s.name, s.age, s.marks);
    }
    fclose(pFile);
}
void searchstudent() {
    Student s;
    int roll = 0;
    int found = 0;

    FILE *pFile = fopen("students.data", "rb");
    if (pFile == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("Enter the roll number: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(Student), 1, pFile) == 1) {
        if (s.rollNo == roll) {
            printf("\n------ Student Found ------\n");
            printf("Roll No: %d | Name: %s | Age: %d | Marks: %.2f\n", 
                   s.rollNo, s.name, s.age, s.marks);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student with roll number %d is not found\n", roll);
    }

    fclose(pFile);
}

void deletestudent() {
    Student s;
    int roll;
    int found = 0;

    FILE *pFile = fopen("students.data", "rb");
    if (pFile == NULL) {
        printf("No records found!\n");
        return;
    }

    FILE *temp = fopen("temp.dat", "wb");
    if (temp == NULL) {
        printf("Error creating temporary file!\n");
        fclose(pFile);
        return;
    }

    printf("Enter Roll No to delete: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(Student), 1, pFile) == 1) {
        if (s.rollNo == roll) {
            found = 1;
            printf("Deleting record of Roll No %d...\n", roll);
        } else {
            fwrite(&s, sizeof(Student), 1, temp);
        }
    }

    fclose(pFile);
    fclose(temp);

    remove("students.data");
    rename("temp.dat", "students.data");

    if (found) {
        printf("Record deleted successfully!\n");
    } else {
        printf("Student with Roll No %d not found\n", roll);
    }
}