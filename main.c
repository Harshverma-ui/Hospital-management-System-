#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BEDS 10

typedef struct Patient {
    int id;
    char name[50];
    int age;
    char gender[10];
    char contact[20];
    char disease[50];
    char history[100];
    int serious;
    char doctorName[50];
    struct Patient *next, *prev;
} Patient;

typedef struct Node {
    Patient *pat;
    struct Node *next;
} Node;

typedef struct Queue {
    Node *front, *rear;
} Queue;

// Global data
Patient *head = NULL;
Queue q1 = {NULL, NULL}, q2 = {NULL, NULL}, q3 = {NULL, NULL};
Queue bedWait = {NULL, NULL};
int beds[MAX_BEDS] = {0};

// Function declarations
void addPatient();
void displayPatients();
void searchPatient();
void editPatient();
void displayDoctors();
void assignDoctor(Patient *p);
void enqueue(Queue *q, Patient *p);
void dequeue(Queue *q);
void viewQueue(Queue q, char *docName);
void bedManagement(Patient *p);
void viewBeds();
void removeFromList(Patient *p);
void clearAllData();
void saveData();
void loadData();
void dischargeBed(int bedNo);

// Queue functions
void enqueue(Queue *q, Patient *p) {
    Node *temp = (Node*)malloc(sizeof(Node));
    temp->pat = p;
    temp->next = NULL;
    if (q->rear == NULL)
        q->front = q->rear = temp;
    else {
        q->rear->next = temp;
        q->rear = temp;
    }
}

void dequeue(Queue *q) {
    if (q->front == NULL) {
        printf("\nNo patients in queue.\n");
        return;
    }
    Node *temp = q->front;
    printf("\nProcessing patient: %s\n", temp->pat->name);
    removeFromList(temp->pat);
    q->front = q->front->next;
    if (q->front == NULL) q->rear = NULL;
    free(temp);
}

// Core functions
void addPatient() {
    Patient *newP = (Patient*)malloc(sizeof(Patient));
    printf("Enter Patient ID: "); scanf("%d", &newP->id);
    printf("Enter Name: "); scanf(" %[^\n]", newP->name);
    printf("Enter Age: "); scanf("%d", &newP->age);
    printf("Enter Gender: "); scanf(" %[^\n]", newP->gender);
    printf("Enter Contact: "); scanf(" %[^\n]", newP->contact);
    printf("Enter Disease: "); scanf(" %[^\n]", newP->disease);
    printf("Enter Medical History: "); scanf(" %[^\n]", newP->history);
    printf("Is Serious (1-Yes/0-No): "); scanf("%d", &newP->serious);

    newP->next = newP->prev = NULL;
    if (head == NULL) head = newP;
    else {
        Patient *temp = head;
        while (temp->next) temp = temp->next;
        temp->next = newP;
        newP->prev = temp;
    }
    assignDoctor(newP);
}

void assignDoctor(Patient *p) {
    if (p->serious) {
        printf("\nSerious case! Giving priority and checking bed...\n");
        bedManagement(p);
    }
    if (p->age <= 18) {
        strcpy(p->doctorName, "Dr. Ritu Aggarwal");
        enqueue(&q1, p);
    } else if (p->age < 60) {
        strcpy(p->doctorName, "Dr. Manish Mishra");
        enqueue(&q2, p);
    } else {
        strcpy(p->doctorName, "Dr. Rohit");
        enqueue(&q3, p);
    }
    printf("Assigned to %s\n", p->doctorName);
}

void displayPatients() {
    Patient *temp = head;
    if (!temp) {
        printf("\nNo patients found.\n");
        return;
    }
    printf("\n--- Patient Records ---\n");
    while (temp) {
        printf("\nID: %d | Name: %s | Age: %d | Disease: %s | Doctor: %s\n",
               temp->id, temp->name, temp->age, temp->disease, temp->doctorName);
        temp = temp->next;
    }
}

void searchPatient() {
    int id, ch;
    char name[50];
    printf("Search by 1.ID or 2.Name: ");
    scanf("%d", &ch);
    Patient *temp = head;
    if (ch == 1) {
        printf("Enter ID: "); scanf("%d", &id);
        while (temp) {
            if (temp->id == id) {
                printf("\nFound: %s, Age %d, Disease: %s, Doctor: %s\n",
                       temp->name, temp->age, temp->disease, temp->doctorName);
                return;
            }
            temp = temp->next;
        }
    } else {
        printf("Enter Name: "); scanf(" %[^\n]", name);
        while (temp) {
            if (strcmp(temp->name, name) == 0) {
                printf("\nFound: ID %d, Age %d, Disease: %s, Doctor: %s\n",
                       temp->id, temp->age, temp->disease, temp->doctorName);
                return;
            }
            temp = temp->next;
        }
    }
    printf("\nPatient not found.\n");
}

void editPatient() {
    int id;
    printf("Enter ID to edit: ");
    scanf("%d", &id);
    Patient *temp = head;
    while (temp) {
        if (temp->id == id) {
            printf("Enter new Contact: "); scanf(" %[^\n]", temp->contact);
            printf("Enter new Disease: "); scanf(" %[^\n]", temp->disease);
            printf("Updated successfully.\n");
            return;
        }
        temp = temp->next;
    }
    printf("Patient not found.\n");
}

void displayDoctors() {
    printf("\n--- Doctors List ---\n");
    printf("1. Dr. Ritu Aggarwal (0-18)\n");
    printf("2. Dr. Manish Mishra (19-59)\n");
    printf("3. Dr. Rohit (60+)\n");
}

void viewQueue(Queue q, char *docName) {
    printf("\nQueue for %s:\n", docName);
    Node *temp = q.front;
    if (!temp) {
        printf("No patients waiting.\n");
        return;
    }
    while (temp) {
        printf("-> %s (Age %d)\n", temp->pat->name, temp->pat->age);
        temp = temp->next;
    }
}

// Bed functions
void bedManagement(Patient *p) {
    for (int i = 0; i < MAX_BEDS; i++) {
        if (beds[i] == 0) {
            beds[i] = 1;
            printf("Patient %s admitted to Bed %d\n", p->name, i + 1);
            return;
        }
    }
    printf("All beds occupied. Added to bed waiting list.\n");
    enqueue(&bedWait, p);
}

void dischargeBed(int bedNo) {
    if (bedNo < 1 || bedNo > MAX_BEDS || beds[bedNo - 1] == 0) {
        printf("Invalid or already free bed.\n");
        return;
    }
    beds[bedNo - 1] = 0;
    printf("Bed %d discharged and now free.\n", bedNo);

    if (bedWait.front != NULL) {
        Patient *nextP = bedWait.front->pat;
        dequeue(&bedWait);
        bedManagement(nextP);
        printf("Next patient from waiting list (%s) admitted.\n", nextP->name);
    }
}

void viewBeds() {
    printf("\n--- Bed Status ---\n");
    for (int i = 0; i < MAX_BEDS; i++) {
        printf("Bed %d: %s\n", i + 1, beds[i] ? "Occupied" : "Free");
    }
}

void removeFromList(Patient *p) {
    if (!p) return;
    if (p->prev) p->prev->next = p->next;
    else head = p->next;
    if (p->next) p->next->prev = p->prev;
    free(p);
}

void clearAllData() {
    Patient *temp = head;
    while (temp) {
        Patient *next = temp->next;
        free(temp);
        temp = next;
    }
    head = NULL;
    q1.front = q1.rear = q2.front = q2.rear = q3.front = q3.rear = bedWait.front = bedWait.rear = NULL;
    for (int i = 0; i < MAX_BEDS; i++) beds[i] = 0;
    remove("patients.txt");
    printf("\nAll data cleared successfully!\n");
}

// Save and load
void saveData() {
    FILE *f = fopen("patients.txt", "w");
    if (!f) return;
    Patient *temp = head;
    while (temp) {
        fprintf(f, "%d,%s,%d,%s,%s,%s,%s,%d,%s\n", temp->id, temp->name, temp->age,
                temp->gender, temp->contact, temp->disease, temp->history,
                temp->serious, temp->doctorName);
        temp = temp->next;
    }
    fclose(f);
}

void loadData() {
    FILE *f = fopen("patients.txt", "r");
    if (!f) return;
    while (!feof(f)) {
        Patient *p = (Patient*)malloc(sizeof(Patient));
        if (fscanf(f, "%d,%[^,],%d,%[^,],%[^,],%[^,],%[^,],%d,%[^\n]\n",
                   &p->id, p->name, &p->age, p->gender, p->contact,
                   p->disease, p->history, &p->serious, p->doctorName) == 9) {
            p->next = p->prev = NULL;
            if (!head) head = p;
            else {
                Patient *t = head;
                while (t->next) t = t->next;
                t->next = p;
                p->prev = t;
            }
        } else free(p);
    }
    fclose(f);
}

// Main
int main() {
    loadData();
    int choice;
    while (1) {
        printf("\n\n==== Hospital Management System ====\n");
        printf("1. Add New Patient\n2. Display Patients\n3. Search Patient\n4. Edit Patient\n");
        printf("5. Display Doctors\n6. View All Queues\n7. Process Next Patient\n8. View Bed Status\n");
        printf("9. Discharge Bed\n10. Save Data\n11. Clear All Data\n12. Exit\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1: addPatient(); break;
        case 2: displayPatients(); break;
        case 3: searchPatient(); break;
        case 4: editPatient(); break;
        case 5: displayDoctors(); break;
        case 6:
            viewQueue(q1, "Dr. Ritu Aggarwal");
            viewQueue(q2, "Dr. Manish Mishra");
            viewQueue(q3, "Dr. Rohit");
            break;
        case 7:
            printf("Select doctor (1-3): ");
            int d; scanf("%d", &d);
            if (d == 1) dequeue(&q1);
            else if (d == 2) dequeue(&q2);
            else dequeue(&q3);
            break;
        case 8: viewBeds(); break;
        case 9:
            printf("Enter bed number to discharge: ");
            int b; scanf("%d", &b);
            dischargeBed(b);
            break;
        case 10: saveData(); printf("Data saved.\n"); break;
        case 11: clearAllData(); break;
        case 12: saveData(); printf("Exiting...\n"); exit(0);
        default: printf("Invalid choice.\n");
        }
    }
}
