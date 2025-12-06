#include <stdio.h>
#include <string.h>

#define MAX 50

// Queue for waiting patients
char queue[MAX][30];
int front = 0, rear = 0;

// Stack for undo actions
char stack[MAX][30];
int top = -1;

void addPatient() {
    if (rear == MAX) {
        printf("\nQueue full! Cannot add more patients.\n");
        return;
    }
    printf("Enter patient name: ");
    scanf("%s", queue[rear]);
    rear++;
    printf("Patient added to waiting list.\n");
}

void treatPatient() {
    if (front == rear) {
        printf("\nNo patients waiting.\n");
        return;
    }
    printf("\nTreating: %s\n", queue[front]);
    
    // Push treated patient to stack
    top++;
    strcpy(stack[top], queue[front]);
    
    front++;
}

void undoTreatment() {
    if (top == -1) {
        printf("\nNo treatment action to undo.\n");
        return;
    }
    printf("\nUndoing treatment of: %s\n", stack[top]);
    
    // Add back to queue
    strcpy(queue[rear], stack[top]);
    rear++;
    top--;
}

void displayWaiting() {
    printf("\n--- Waiting Patients ---\n");
    if (front == rear) {
        printf("No patients waiting.\n");
        return;
    }
    for (int i = front; i < rear; i++)
        printf("%s\n", queue[i]);
}

void displayTreated() {
    printf("\n--- Treated Patients (Undo List) ---\n");
    if (top == -1) {
        printf("No patients treated yet.\n");
        return;
    }
    for (int i = top; i >= 0; i--)
        printf("%s\n", stack[i]);
}

int main() {
    int choice;

    while (1) {
        printf("\n\n*** Hospital Patient Management ***\n");
        printf("1. Add Patient\n");
        printf("2. Treat Next Patient\n");
        printf("3. Undo Last Treatment\n");
        printf("4. View Waiting Patients\n");
        printf("5. View Treated Patients\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addPatient(); break;
            case 2: treatPatient(); break;
            case 3: undoTreatment(); break;
            case 4: displayWaiting(); break;
            case 5: displayTreated(); break;
            case 6: return 0;
            default: printf("\nInvalid choice.\n");
        }
    }
}

