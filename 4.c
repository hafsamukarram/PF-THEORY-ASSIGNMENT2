#include <stdio.h>
#include <stdlib.h>

const int MAX_SIZE = 5;
int stack[5];
int top = -1;

void push(int value) {
    if (top >= MAX_SIZE - 1) {
        printf("\nStack Overflow.\n");
    } else {
        top++;
        stack[top] = value;
        printf("\n%d pushed to stack.\n", value);
    }
}

void pop() {
    if (top < 0) {
        printf("\nStack Underflow.\n");
    } else {
        printf("\n%d popped from stack.\n", stack[top]);
        top--;
    }
}

void peek() {
    if (top < 0) {
        printf("\nStack is empty.\n");
    } else {
        printf("\nTop element is %d.\n", stack[top]);
    }
}

void display() {
    int i;
    if (top < 0) {
        printf("\nStack is empty.\n");
    } else {
        printf("\nStack elements:\n");
        for (i = top; i >= 0; i--) {
            printf("| %d |\n", stack[i]);
        }
        printf("-----\n");
    }
}

int main() {
    int choice;
    int value;

    do {
        printf("\nStack Operations Menu:\n");
        printf("1. PUSH\n");
        printf("2. POP\n");
        printf("3. PEEK\n");
        printf("4. DISPLAY\n");
        printf("5. EXIT\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to push: ");
                scanf("%d", &value);
                push(value);
                break;
            case 2:
                pop();
                break;
            case 3:
                peek();
                break;
            case 4:
                display();
                break;
            case 5:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 5);

    return 0;
}

