#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 5
#define NAME_LEN 50
#define BATCH_LEN 20
#define MEMBERSHIP_LEN 20

typedef struct {
    int studentID;
    char name[NAME_LEN];
    char batch[BATCH_LEN];
    char membership[MEMBERSHIP_LEN];
} Student;

typedef struct {
    Student *records;
    size_t size;
    size_t capacity;
} Database;


void alloc_fail(const char *msg) {
    fprintf(stderr, "Memory allocation failed: %s\n", msg);
    exit(EXIT_FAILURE);
}

void file_fail(const char *msg) {
    fprintf(stderr, "File error: %s\n", msg);
}


void initDatabase(Database *db) {
    db->size = 0;
    db->capacity = INITIAL_CAPACITY;
    db->records = malloc(db->capacity * sizeof(Student));
    if (!db->records) alloc_fail("initDatabase");
}

void ensureCapacity(Database *db) {
    if (db->size < db->capacity) return;
    db->capacity *= 2;
    Student *tmp = realloc(db->records, db->capacity * sizeof(Student));
    if (!tmp) alloc_fail("ensureCapacity");
    db->records = tmp;
}


void loadDatabase(Database *db, const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        printf("No database file found. Starting new database.\n");
        return;
    }

    Student s;
    while (fread(&s, sizeof(Student), 1, f)) {
        ensureCapacity(db);
        db->records[db->size++] = s;
    }
    fclose(f);
}

void saveDatabase(Database *db, const char *filename) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        file_fail("Unable to open file for writing");
        return;
    }
    fwrite(db->records, sizeof(Student), db->size, f);
    fclose(f);
}


int findStudent(Database *db, int studentID) {
    for (size_t i = 0; i < db->size; ++i) {
        if (db->records[i].studentID == studentID) return (int)i;
    }
    return -1;
}

void addStudent(Database *db, const char *filename) {
    Student s;
    printf("Enter student ID: ");
    scanf("%d", &s.studentID);
    if (findStudent(db, s.studentID) != -1) {
        printf("Student ID already exists.\n");
        return;
    }
    printf("Enter name: ");
    scanf(" %[^\n]s", s.name);
    printf("Enter batch: ");
    scanf(" %[^\n]s", s.batch);
    printf("Enter membership type: ");
    scanf(" %[^\n]s", s.membership);

    ensureCapacity(db);
    db->records[db->size++] = s;

    
    FILE *f = fopen(filename, "ab");
    if (!f) { file_fail("Unable to open file for append"); return; }
    fwrite(&s, sizeof(Student), 1, f);
    fclose(f);

    printf("Student added successfully.\n");
}

void updateStudent(Database *db, const char *filename) {
    int id;
    printf("Enter student ID to update: ");
    scanf("%d", &id);
    int idx = findStudent(db, id);
    if (idx == -1) { printf("Student not found.\n"); return; }

    printf("Enter new batch (current: %s): ", db->records[idx].batch);
    scanf(" %[^\n]s", db->records[idx].batch);
    printf("Enter new membership (current: %s): ", db->records[idx].membership);
    scanf(" %[^\n]s", db->records[idx].membership);

    /* Save entire database to file */
    saveDatabase(db, filename);
    printf("Student updated successfully.\n");
}

void deleteStudent(Database *db, const char *filename) {
    int id;
    printf("Enter student ID to delete: ");
    scanf("%d", &id);
    int idx = findStudent(db, id);
    if (idx == -1) { printf("Student not found.\n"); return; }

    
    for (size_t i = idx; i < db->size - 1; ++i) {
        db->records[i] = db->records[i + 1];
    }
    db->size--;

    
    saveDatabase(db, filename);
    printf("Student deleted successfully.\n");
}


void displayAll(Database *db) {
    if (db->size == 0) { printf("No student records.\n"); return; }
    printf("\nAll Student Records:\n");
    printf("ID\tName\t\tBatch\tMembership\n");
    printf("---------------------------------------------\n");
    for (size_t i = 0; i < db->size; ++i) {
        printf("%d\t%s\t%s\t%s\n",
               db->records[i].studentID,
               db->records[i].name,
               db->records[i].batch,
               db->records[i].membership);
    }
}

void displayBatch(Database *db) {
    char batch[BATCH_LEN];
    printf("Enter batch to display: ");
    scanf(" %[^\n]s", batch);
    printf("\nStudents in batch %s:\n", batch);
    printf("ID\tName\tMembership\n");
    printf("----------------------------\n");
    for (size_t i = 0; i < db->size; ++i) {
        if (strcmp(db->records[i].batch, batch) == 0) {
            printf("%d\t%s\t%s\n",
                   db->records[i].studentID,
                   db->records[i].name,
                   db->records[i].membership);
        }
    }
}


void menu(Database *db, const char *filename) {
    int choice;
    do {
        printf("\n--- Student Database Menu ---\n");
        printf("1. Register new student\n");
        printf("2. Update student\n");
        printf("3. Delete student\n");
        printf("4. View all students\n");
        printf("5. Generate batch report\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addStudent(db, filename); break;
            case 2: updateStudent(db, filename); break;
            case 3: deleteStudent(db, filename); break;
            case 4: displayAll(db); break;
            case 5: displayBatch(db); break;
            case 6: saveDatabase(db, filename); printf("Exiting...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 6);
}


int main() {
    Database db;
    const char *filename = "students.dat";
    initDatabase(&db);
    loadDatabase(&db, filename);
    menu(&db, filename);
    free(db.records);
    return 0;
}

