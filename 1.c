#include <stdio.h>
#include <string.h>
#include <stdlib.h>

const int MAX_BOOKS = 100;
const int TITLE_LEN = 50;

int findBook(int isbns[], int count, int isbn);
void addBook(int isbns[], char titles[][TITLE_LEN], float prices[], int quantities[], int *count);
void processSale(int isbns[], char titles[][TITLE_LEN], float prices[], int quantities[], int count);
void lowStockReport(int isbns[], char titles[][TITLE_LEN], float prices[], int quantities[], int count);
void displayMenu();

int main() {
    int isbns[MAX_BOOKS];
    char titles[MAX_BOOKS][TITLE_LEN];
    float prices[MAX_BOOKS];
    int quantities[MAX_BOOKS];
    int bookCount = 0;
    int choice;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBook(isbns, titles, prices, quantities, &bookCount);
                break;
            case 2:
                processSale(isbns, titles, prices, quantities, bookCount);
                break;
            case 3:
                lowStockReport(isbns, titles, prices, quantities, bookCount);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}

void displayMenu() {
    printf("\nBook Inventory System\n");
    printf("1. Add New Book\n");
    printf("2. Process a Sale\n");
    printf("3. Generate Low-Stock Report\n");
    printf("4. Exit\n");
    printf("Enter choice: ");
}

int findBook(int isbns[], int count, int isbn) {
    int i;
    for (i = 0; i < count; i++) {
        if (isbns[i] == isbn) {
            return i;
        }
    }
    return -1;
}

void addBook(int isbns[], char titles[][TITLE_LEN], float prices[], int quantities[], int *count) {
    if (*count >= MAX_BOOKS) {
        printf("Inventory full\n");
        return;
    }

    int isbn;
    printf("Enter ISBN: ");
    if (scanf("%d", &isbn) != 1) return;

    if (findBook(isbns, *count, isbn) != -1) {
        printf("ISBN already exists\n");
        return;
    }

    isbns[*count] = isbn;
    printf("Enter Title: ");
    if (scanf(" %49[^\n]", titles[*count]) != 1) return;
    printf("Enter Price: ");
    if (scanf("%f", &prices[*count]) != 1) return;
    printf("Enter Quantity: ");
    if (scanf("%d", &quantities[*count]) != 1) return;

    (*count)++;
    printf("Book added\n");
}

void processSale(int isbns[], char titles[][TITLE_LEN], float prices[], int quantities[], int count) {
    int isbn;
    int quantitySold;

    if (count == 0) {
        printf("No books in inventory\n");
        return;
    }

    printf("Enter ISBN for sale: ");
    if (scanf("%d", &isbn) != 1) return;

    int index = findBook(isbns, count, isbn);

    if (index == -1) {
        printf("Book not found\n");
        return;
    }

    printf("Enter quantity sold: ");
    if (scanf("%d", &quantitySold) != 1) return;

    if (quantitySold > quantities[index]) {
        printf("Error: Out of stock (only %d available)\n", quantities[index]);
        return;
    }

    quantities[index] -= quantitySold;
    printf("Sale processed. New quantity for %s: %d\n", titles[index], quantities[index]);
}

void lowStockReport(int isbns[], char titles[][TITLE_LEN], float prices[], int quantities[], int count) {
    int lowCount = 0;
    int i;

    if (count == 0) {
        printf("No books in inventory\n");
        return;
    }

    printf("\n--- Low Stock Report (Quantity < 5) ---\n");
    printf("%-10s %-30s %-10s %s\n", "ISBN", "Title", "Price", "Quantity");
    printf("----------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        if (quantities[i] < 5) {
            printf("%-10d %-30s %-10.2f %d\n", isbns[i], titles[i], prices[i], quantities[i]);
            lowCount++;
        }
    }

    if (lowCount == 0) {
        printf("No books are currently low on stock\n");
    }
    printf("----------------------------------------------------------\n");
}

