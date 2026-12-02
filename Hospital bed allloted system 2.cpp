

#include <stdio.h>
#include <string.h>

#define BEDS 5
#define MAXQ 10


int bed[BEDS][2];


char patient[BEDS][30];
char doctor[3][30] = {"Dr. Sharma", "Dr. Mehta", "Dr. Singh"};


char queue[MAXQ][30];
int front = 0, rear = -1;

int searchFreeBed() {
    int i;
    for (i = 0; i < BEDS; i++) {
        if (bed[i][0] == 0)
            return i;
    }
    return -1;   
}

void allotBed() {
    char name[30];
    int i;

    printf("Enter patient name: ");
    scanf("%s", name);

    i = searchFreeBed();
    if (i == -1) {
       
        if (rear == MAXQ - 1) {
            printf("Waiting list is full.\n");
        } else {
            rear++;
            strcpy(queue[rear], name);
            printf("No bed free. %s added to waiting queue.\n", name);
        }
    } else {
        bed[i][0] = 1;
        strcpy(patient[i], name);
        printf("Bed No %d allotted to %s, Doctor: %s\n", i + 1, name, doctor[bed[i][1]]);
    }
}

void dischargePatient() {
    int no;
    printf("Enter bed number: ");
    scanf("%d", &no);

    if (no < 1 || no > BEDS || bed[no - 1][0] == 0) {
        printf("Invalid bed or bed already free.\n");
        return;
    }
    printf("%s discharged from bed %d.\n", patient[no - 1], no);

    if (front <= rear) {
        
        strcpy(patient[no - 1], queue[front]);
        front++;
        printf("Waiting patient %s got bed %d, Doctor: %s\n",
               patient[no - 1], no, doctor[bed[no - 1][1]]);
    } else {
        bed[no - 1][0] = 0;
        strcpy(patient[no - 1], "");
    }
}

void searchBed() {
    int no;
    printf("Enter bed number: ");
    scanf("%d", &no);

    if (no < 1 || no > BEDS) {
        printf("Invalid bed number.\n");
        return;
    }
    if (bed[no - 1][0] == 1)
        printf("Bed %d: Patient = %s, Doctor = %s\n", no, patient[no - 1], doctor[bed[no - 1][1]]);
    else
        printf("Bed %d is free. Doctor: %s\n", no, doctor[bed[no - 1][1]]);
}

void display() {
    int i;
    printf("\nBed  Status    Patient     Doctor\n");
    for (i = 0; i < BEDS; i++) {
        printf("%d    %s  %-10s  %s\n", i + 1,
               bed[i][0] ? "Occupied" : "Free    ",
               bed[i][0] ? patient[i] : "-",
               doctor[bed[i][1]]);
    }
    printf("\nWaiting queue: ");
    if (front > rear)
        printf("empty");
    else {
        for (i = front; i <= rear; i++)
            printf("%s  ", queue[i]);
    }
    printf("\n");
}

int main() {
    int choice, i;

    
    for (i = 0; i < BEDS; i++) {
        bed[i][0] = 0;
        bed[i][1] = i % 3;
    }

    do {
        printf("\n--- HOSPITAL BED ALLOTMENT ---\n");
        printf("1. Allot bed\n2. Discharge patient\n3. Search bed\n4. Display all\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) allotBed();
        else if (choice == 2) dischargePatient();
        else if (choice == 3) searchBed();
        else if (choice == 4) display();
    } while (choice != 5);

    return 0;
}
