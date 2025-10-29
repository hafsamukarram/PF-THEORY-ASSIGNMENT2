#include <stdio.h>
#include <string.h>

int codes[] = {1, 2, 3, 4};
int stock[] = {50, 10, 20, 8};
float prices[] = {100.0, 200.0, 300.0, 150.0};
char *names[] = {"Product A", "Product B", "Product C", "Product D"};
const int inventory_size = 4;

char customerName[50];
char customerCNIC[15];
float cartTotal = 0.0;
float finalBill = 0.0;
int cartQuantities[4] = {0, 0, 0, 0};

void getCustomerInfo() {
    printf("\n--- Customer Information ---\n");
    printf("Enter Customer Name: ");
    scanf("%s", customerName);
    printf("Enter Customer CNIC (e.g., 12345-6789012-3): ");
    scanf("%s", customerCNIC);
}

void displayInventory() {
    int i;
    printf("\n--- Available Inventory ---\n");
    printf("Code | Name      | Stock | Price\n");
    printf("--------------------------------\n");
    for (i = 0; i < inventory_size; i++) {
        printf("%03d  | %-9s | %-5d | $%.2f\n", codes[i], names[i], stock[i], prices[i]);
    }
}

void addToCart() {
    int code;
    int quantity;
    int i;
    int found = 0;
    
    displayInventory();

    printf("\n--- Add Item to Cart ---\n");
    printf("Enter Product Code (1-4) or 0 to finish: ");
    scanf("%d", &code);

    while (code != 0) {
        found = 0;
        for (i = 0; i < inventory_size; i++) {
            if (codes[i] == code) {
                found = 1;
                printf("Enter Quantity: ");
                scanf("%d", &quantity);

                if (quantity > 0 && quantity <= stock[i]) {
                    stock[i] -= quantity;
                    cartQuantities[i] += quantity;
                    cartTotal += quantity * prices[i];
                    printf("Added %d of %s to cart. Current total: $%.2f\n", quantity, names[i], cartTotal);
                } else if (quantity > stock[i]) {
                    printf("Error: Insufficient stock. Only %d available.\n", stock[i]);
                } else {
                    printf("Error: Invalid quantity.\n");
                }
                break;
            }
        }

        if (!found) {
            printf("Error: Invalid product code.\n");
        }
        
        printf("\nEnter next Product Code (1-4) or 0 to finish: ");
        scanf("%d", &code);
    }
}

void displayBill() {
    char promo[20];
    int check;
    float discount = 0.0;
    
    finalBill = cartTotal;

    printf("\n--- Checkout: Total Bill ---\n");
    printf("Subtotal: $%.2f\n", cartTotal);

    printf("Do you have a promocode? (1 for Yes, 0 for No): ");
    scanf("%d", &check);

    if (check == 1) {
        printf("Enter promocode (Eid2025): ");
        scanf("%s", promo);
        if (strcmp(promo, "Eid2025") == 0) {
            discount = cartTotal * 0.25;
            finalBill = cartTotal - discount;
            printf("Promocode 'Eid2025' applied! 25%% Discount: -$%.2f\n", discount);
        } else {
            printf("Invalid promocode.\n");
        }
    }

    printf("--- Final Total: $%.2f ---\n", finalBill);
}

void showInvoice() {
    int i;
    int items_in_cart = 0;
    float discount = 0.0;

    printf("\n\n****************************************\n");
    printf("*********** Sales Invoice **************\n");
    printf("****************************************\n");
    printf("Customer: %s\n", customerName);
    printf("CNIC: %s\n", customerCNIC);
    printf("----------------------------------------\n");
    printf("Item | Qty | Price | Subtotal\n");
    printf("----------------------------------------\n");

    for (i = 0; i < inventory_size; i++) {
        if (cartQuantities[i] > 0) {
            printf("%s | %-3d | $%-5.2f | $%.2f\n", 
                   names[i], 
                   cartQuantities[i], 
                   prices[i], 
                   cartQuantities[i] * prices[i]);
            items_in_cart = 1;
        }
    }
    
    if (!items_in_cart) {
        printf("No items purchased.\n");
    }

    printf("----------------------------------------\n");
    printf("Gross Total: $%.2f\n", cartTotal);
    
    discount = cartTotal - finalBill;
    if (discount > 0.0) {
        printf("Discount (25%%): -$%.2f\n", discount);
    }

    printf("Net Payable: $%.2f\n", finalBill);
    printf("****************************************\n\n");
}

void exitSystem() {
    printf("Exiting system. Thank you!\n");
}

int main() {
    int choice;

    getCustomerInfo();
    
    do {
        printf("\n\n--- Supermarket Menu ---\n");
        printf("1. Display Inventory\n");
        printf("2. Add Item to Cart\n");
        printf("3. Display Total Bill\n");
        printf("4. Show Invoice\n");
        printf("5. Exit the System\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayInventory();
                break;
            case 2:
                addToCart();
                break;
            case 3:
                displayBill();
                break;
            case 4:
                showInvoice();
                break;
            case 5:
                exitSystem();
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}

