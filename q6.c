#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "members.dat"
typedef struct {
  int studentID;
  char fullName[100];
  char batch[20];
  char membershipType[10];  
  char regDate[12];     
  char dob[12];
  char interest[10]; 
} Student;
Student *db = NULL;
int dbCount = 0;
int dbCapacity = 0;
void ensureCapacity() {
  if (dbCount >= dbCapacity) {
    dbCapacity = (dbCapacity == 0) ? 10 : dbCapacity * 2;
    db = realloc(db, dbCapacity * sizeof(Student));
    if (!db) {
      printf("Memory allocation failed.\n");
      exit(1);
    }
  }
}
int findStudentByID(int id) {
  for (int i = 0; i < dbCount; i++) {
    if (db[i].studentID == id)
      return i;
  }
  return -1;
}
void loadDatabase(const char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (!fp) return;
  Student temp;
  while (fread(&temp, sizeof(Student), 1, fp) == 1) {
    ensureCapacity();
    db[dbCount++] = temp;
  }
  fclose(fp);
}
void saveDatabase(const char *filename) {
  FILE *fp = fopen(filename, "wb");
  if (!fp) {
    printf("Error saving database!\n");
    return;
  }
  fwrite(db, sizeof(Student), dbCount, fp);
  fclose(fp);
}
void addStudentFile(Student s, const char *filename) {
  FILE *fp = fopen(filename, "ab");
  if (!fp) {
    printf("Could not open file to append.\n");
    return;
  }
  fwrite(&s, sizeof(Student), 1, fp);
  fclose(fp);
}
void registerStudent() {
  Student s;
  printf("Enter Student ID: ");
  scanf("%d", &s.studentID);
  if (findStudentByID(s.studentID) != -1) {
    printf("Error: Student ID already exists.\n");
    return;
  }
  printf("Full Name: ");
  getchar();
  fgets(s.fullName, 100, stdin);
  s.fullName[strcspn(s.fullName, "\n")] = 0;
  printf("Batch (CS/SE/AI/Cyber Security): ");
  fgets(s.batch, 20, stdin);
  s.batch[strcspn(s.batch, "\n")] = 0;
  printf("Membership Type (IEEE/ACM): ");
  fgets(s.membershipType, 10, stdin);
  s.membershipType[strcspn(s.membershipType, "\n")] = 0;
  printf("Registration Date (YYYY-MM-DD): ");
  fgets(s.regDate, 12, stdin);
  s.regDate[strcspn(s.regDate, "\n")] = 0;
  printf("Date of Birth (YYYY-MM-DD): ");
  fgets(s.dob, 12, stdin);
  s.dob[strcspn(s.dob, "\n")] = 0;
  printf("Interest (IEEE/ACM/Both): ");
  fgets(s.interest, 10, stdin);
  s.interest[strcspn(s.interest, "\n")] = 0;
  ensureCapacity();
  db[dbCount++] = s;
  addStudentFile(s, FILENAME);
  printf("Student Registered!\n");
}
void updateStudent() {
  int id;
  printf("Enter ID to update: ");
  scanf("%d", &id);

  int idx = findStudentByID(id);
  if (idx == -1) {
    printf("Student not found.\n");
    return;
  }
  printf("Update Batch: ");
  getchar();
  fgets(db[idx].batch, 20, stdin);
  db[idx].batch[strcspn(db[idx].batch, "\n")] = 0;
  printf("Update Membership Type (IEEE/ACM): ");
  fgets(db[idx].membershipType, 10, stdin);
  db[idx].membershipType[strcspn(db[idx].membershipType, "\n")] = 0;
  saveDatabase(FILENAME);
  printf("Record updated.\n");
}
void deleteStudent() {
  int id;
  printf("Enter ID to delete: ");
  scanf("%d", &id);
  int idx = findStudentByID(id);
  if (idx == -1) {
    printf("Student not found.\n");
    return;
  }
  for (int i = idx; i < dbCount - 1; i++)
    db[i] = db[i + 1];
  dbCount--;
  saveDatabase(FILENAME);
  printf("Record deleted.\n");
}
void listAllStudents() {
  if (dbCount == 0) {
    printf("No records found.\n");
    return;
  }
  for (int i = 0; i < dbCount; i++) {
    printf("\nID: %d\n", db[i].studentID);
    printf("Name: %s\n", db[i].fullName);
    printf("Batch: %s\n", db[i].batch);
    printf("Membership: %s\n", db[i].membershipType);
    printf("Interest: %s\n", db[i].interest);
    printf("-----------------------------\n");
  }
}
void batchReport() {
  char batch[20];
  char type[10];
  printf("Enter Batch (CS/SE/AI/Cyber Security): ");
  getchar();
  fgets(batch, 20, stdin);
  batch[strcspn(batch, "\n")] = 0;
  printf("Filter Membership (IEEE/ACM/Both): ");
  fgets(type, 10, stdin);
  type[strcspn(type, "\n")] = 0;
  for (int i = 0; i < dbCount; i++) {
    if (strcmp(db[i].batch, batch) == 0 &&
      (strcmp(type, "Both") == 0 || strcmp(db[i].membershipType, type) == 0)) {
      printf("\nID: %d | %s | %s\n", db[i].studentID, db[i].fullName, db[i].membershipType);
    }
  }
}
void menu() {
  int choice;
  while (1) {
    printf("\n--- Membership System ---\n");
    printf("1. Register Student\n");
    printf("2. Update Student Membership/Batch\n");
    printf("3. Delete Student\n");
    printf("4. View All Students\n");
    printf("5. Batch-wise Report\n");
    printf("6. Exit\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    switch (choice) {
      case 1: registerStudent(); break;
      case 2: updateStudent(); break;
      case 3: deleteStudent(); break;
      case 4: listAllStudents(); break;
      case 5: batchReport(); break;
      case 6: saveDatabase(FILENAME); exit(0);
      default: printf("Invalid choice.\n");
    }
  }
}
int main() {
  loadDatabase(FILENAME);
  menu();
  return 0;
}
