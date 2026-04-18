#include <stdio.h>
#include "user.h"
#include "donor.h"
#include "request.h"

void userMenu(const char username[])
{
    int choice;
    int hasDonor;

    do
    {
        hasDonor = hasDonorInfo(username);

        printf("\n===== USER MENU =====\n");
        printf("Logged in as: %s\n", username);

        if (!hasDonor)
        {
            printf("1. Add donor info\n");
            printf("2. Search donor by blood group\n");
            printf("3. View all donors\n");
            printf("4. Make blood request\n");
            printf("5. My requests\n");
            printf("6. Logout\n");
        }
        else
        {
            printf("1. Update my donor info\n");
            printf("2. Delete my donor info\n");
            printf("3. Search donor by blood group\n");
            printf("4. View all donors\n");
            printf("5. Make blood request\n");
            printf("6. My requests\n");
            printf("7. Logout\n");
        }

        printf("Enter choice: ");
        scanf("%d", &choice);

        if (!hasDonor)
        {
            switch (choice)
            {
            case 1:
                addDonor(username);
                break;
            case 2:
                searchDonorByBloodGroup();
                break;
            case 3:
                viewAllDonors();
                break;
            case 4:
                addRequest(username);
                break;
            case 5:
                viewMyRequests(username);
                break;
            case 6:
                printf("User logged out.\n");
                break;
            default:
                printf("Invalid choice!\n");
            }
        }
        else
        {
            switch (choice)
            {
            case 1:
                updateOwnDonor(username);
                break;
            case 2:
                deleteOwnDonor(username);
                break;
            case 3:
                searchDonorByBloodGroup();
                break;
            case 4:
                viewAllDonors();
                break;
            case 5:
                addRequest(username);
                break;
            case 6:
                viewMyRequests(username);
                break;
            case 7:
                printf("User logged out.\n");
                break;
            default:
                printf("Invalid choice!\n");
            }
        }

    } while ((!hasDonor && choice != 6) || (hasDonor && choice != 7));
}