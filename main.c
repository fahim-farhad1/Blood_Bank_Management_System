#include <stdio.h>
#include <string.h>
#include "auth.h"
#include "admin.h"
#include "user.h"

int main() {
    int choice;
    char username[50];
    char role[20];

    do {
        printf("\n===== BLOOD BANK MANAGEMENT SYSTEM =====\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                if (loginUser(username, role)) {
                    printf("Login successful!\n");
                    if (strcmp(role, "admin") == 0) {
                        adminMenu();
                    } else {
                        userMenu(username);
                    }
                } else {
                    printf("Invalid username or password!\n");
                }
                break;
            case 3:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 3);

    return 0;
}