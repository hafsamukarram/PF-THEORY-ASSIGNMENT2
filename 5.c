#include <stdio.h>
#include <string.h>

const int MASK = 18;

void reverse(char *s) {
    int i, j, len;
    char t;
    len = strlen(s);
    i = 0;
    j = len - 1;
    while (i < j) {
        t = s[i];
        s[i] = s[j];
        s[j] = t;
        i++;
        j--;
    }
}

void encode(char *s) {
    int i, len;
    len = strlen(s);
    reverse(s);
    i = 0;
    while (i < len) {
        s[i] = s[i] ^ MASK;
        i++;
    }
    printf("Encoded message: %s\n", s);
}

void decode(char *s) {
    int i, len;
    len = strlen(s);
    i = 0;
    while (i < len) {
        s[i] = s[i] ^ MASK;
        i++;
    }
    reverse(s);
    printf("Decoded message: %s\n", s);
}

int main() {
    int choice;
    char msg[1000];
    
    choice = 0;
    while (choice != 3) {
        printf("\nMenu:\n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        
        if (scanf("%d", &choice) != 1) {
            choice = 0;
        }
        while (getchar() != '\n');
        
        if (choice == 1) {
            printf("Enter message to encode: ");
            fgets(msg, 1000, stdin);
            msg[strcspn(msg, "\n")] = 0;
            encode(msg);
        } else if (choice == 2) {
            printf("Enter message to decode: ");
            fgets(msg, 1000, stdin);
            msg[strcspn(msg, "\n")] = 0;
            decode(msg);
        } else if (choice == 3) {
            printf("Exiting program.\n");
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

