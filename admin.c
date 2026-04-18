#include <stdio.h>
#include "admin.h"
#include "donor.h"
#include "request.h"
#include "stock.h"

void adminMenu()
{
    int choice;

    do
    {
        printf("\n===== ADMIN MENU =====\n");
        printf("1. View all donors\n");
        printf("2. Search donor by blood group\n");
        printf("3. Delete donor by ID\n");
        printf("4. View all requests\n");
        printf("5. Update request status\n");
        printf("6. Delete request by ID\n");
        printf("7. Add blood stock\n");
        printf("8. View blood stock\n");
        printf("9. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            viewAllDonors();
            break;
        case 2:
            searchDonorByBloodGroup();
            break;
        case 3:
            deleteDonorById();
            break;
        case 4:
            viewAllRequests();
            break;
        case 5:
            updateRequestStatus();
            break;
        case 6:
            deleteRequestById();
            break;
        case 7:
            addStock();
            break;
        case 8:
            viewStock();
            break;
        case 9:
            printf("Admin logged out.\n");
            break;
        default:
            printf("Invalid choice!\n");
        }

    } while (choice != 9);
}