#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "donor.h"
#include "common.h"
#include "utils.h"
#include "request.h"

static void normalizeBloodGroup(char bg[])
{
    int i, j = 0;
    char temp[10];

    for (i = 0; bg[i] != '\0'; i++)
    {
        if (bg[i] != ' ' && bg[i] != '\n' && bg[i] != '\t')
        {
            temp[j] = (char)toupper((unsigned char)bg[i]);
            j++;
        }
    }
    temp[j] = '\0';

    strcpy(bg, temp);
}

static int parseDonorLine(const char line[], Donor *d)
{
    return sscanf(line, "%d|%49[^|]|%99[^|]|%d|%9[^|]|%4[^|]|%19[^|]|%149[^|]|%d",
                  &d->donorId,
                  d->ownerUsername,
                  d->name,
                  &d->age,
                  d->gender,
                  d->bloodGroup,
                  d->phone,
                  d->address,
                  &d->available) == 9;
}

static int getNextDonorId()
{
    FILE *fp = fopen(DONORS_FILE, "r");
    Donor d;
    char line[500];
    int lastId = 0;

    if (fp == NULL)
    {
        return 1;
    }

    while (fgets(line, sizeof(line), fp))
    {
        if (parseDonorLine(line, &d))
        {
            lastId = d.donorId;
        }
    }

    fclose(fp);
    return lastId + 1;
}

static int donorExistsByUsername(const char username[])
{
    FILE *fp = fopen(DONORS_FILE, "r");
    Donor d;
    char line[500];

    if (fp == NULL)
    {
        return 0;
    }

    while (fgets(line, sizeof(line), fp))
    {
        if (parseDonorLine(line, &d))
        {
            if (strcmp(d.ownerUsername, username) == 0)
            {
                fclose(fp);
                return 1;
            }
        }
    }

    fclose(fp);
    return 0;
}

void addDonor(const char username[])
{
    FILE *fp;
    Donor d;

    if (donorExistsByUsername(username))
    {
        printf("You already added donor info. Please update your donor profile.\n");
        return;
    }

    fp = fopen(DONORS_FILE, "a");
    if (fp == NULL)
    {
        printf("Error opening donors file!\n");
        return;
    }

    d.donorId = getNextDonorId();
    strcpy(d.ownerUsername, username);

    printf("Enter donor name: ");
    clearInputBuffer();
    fgets(d.name, sizeof(d.name), stdin);
    removeNewline(d.name);

    printf("Enter age: ");
    scanf("%d", &d.age);

    printf("Enter gender: ");
    scanf("%9s", d.gender);

    printf("Enter blood group: ");
    scanf("%4s", d.bloodGroup);
    normalizeBloodGroup(d.bloodGroup);

    printf("Enter phone: ");
    scanf("%19s", d.phone);

    printf("Enter address: ");
    clearInputBuffer();
    fgets(d.address, sizeof(d.address), stdin);
    removeNewline(d.address);

    printf("Available? (1=yes, 0=no): ");
    scanf("%d", &d.available);

    fprintf(fp, "%d|%s|%s|%d|%s|%s|%s|%s|%d\n",
            d.donorId,
            d.ownerUsername,
            d.name,
            d.age,
            d.gender,
            d.bloodGroup,
            d.phone,
            d.address,
            d.available);

    fclose(fp);
    printf("Donor info added successfully!\n");
}

void viewAllDonors()
{
    FILE *fp = fopen(DONORS_FILE, "r");
    Donor d;
    int found = 0;
    char line[500];

    if (fp == NULL)
    {
        printf("No donor file found!\n");
        return;
    }

    printf("\n--- Donor List ---\n");

    while (fgets(line, sizeof(line), fp))
    {
        if (parseDonorLine(line, &d))
        {
            found = 1;
            printf("ID: %d | Owner: %s | Name: %s | Age: %d | Gender: %s | Blood: %s | Phone: %s | Address: %s | Available: %s\n",
                   d.donorId,
                   d.ownerUsername,
                   d.name,
                   d.age,
                   d.gender,
                   d.bloodGroup,
                   d.phone,
                   d.address,
                   d.available == 1 ? "Yes" : "No");
        }
    }

    if (!found)
    {
        printf("No donors found.\n");
    }

    fclose(fp);
}

void searchDonorByBloodGroup()
{
    FILE *fp = fopen(DONORS_FILE, "r");
    Donor d;
    char blood[5];
    char line[500];
    int found = 0;

    if (fp == NULL)
    {
        printf("No donor file found!\n");
        return;
    }

    printf("Enter blood group to search: ");
    scanf("%4s", blood);
    normalizeBloodGroup(blood);

    printf("\n--- Search Result ---\n");

    while (fgets(line, sizeof(line), fp))
    {
        if (parseDonorLine(line, &d))
        {
            normalizeBloodGroup(d.bloodGroup);

            if (strcmp(d.bloodGroup, blood) == 0 && d.available == 1)
            {
                found = 1;
                printf("ID: %d | Name: %s | Blood: %s | Phone: %s | Address: %s | Available: %s\n",
                       d.donorId,
                       d.name,
                       d.bloodGroup,
                       d.phone,
                       d.address,
                       d.available == 1 ? "Yes" : "No");
            }
        }
    }

    if (!found)
    {
        printf("No available donor found for %s\n", blood);
    }

    fclose(fp);
}

void updateOwnDonor(const char username[])
{
    FILE *fp = fopen(DONORS_FILE, "r");
    FILE *temp = fopen("data/temp_donors.txt", "w");
    Donor d;
    char line[500];
    int found = 0;
    int choice;

    if (fp == NULL || temp == NULL)
    {
        printf("File error!\n");
        return;
    }

    while (fgets(line, sizeof(line), fp))
    {
        if (parseDonorLine(line, &d))
        {
            if (strcmp(d.ownerUsername, username) == 0)
            {
                found = 1;

                printf("\n--- Your Donor Info ---\n");
                printf("1. Name        : %s\n", d.name);
                printf("2. Age         : %d\n", d.age);
                printf("3. Gender      : %s\n", d.gender);
                printf("4. Blood Group : %s\n", d.bloodGroup);
                printf("5. Phone       : %s\n", d.phone);
                printf("6. Address     : %s\n", d.address);
                printf("7. Available   : %s\n", d.available == 1 ? "Yes" : "No");

                printf("\nWhich field do you want to update?\n");
                printf("1. Name\n");
                printf("2. Age\n");
                printf("3. Gender\n");
                printf("4. Blood Group\n");
                printf("5. Phone\n");
                printf("6. Address\n");
                printf("7. Availability\n");
                printf("Enter choice: ");
                scanf("%d", &choice);

                switch (choice)
                {
                case 1:
                    printf("Enter new donor name: ");
                    clearInputBuffer();
                    fgets(d.name, sizeof(d.name), stdin);
                    removeNewline(d.name);
                    break;

                case 2:
                    printf("Enter new age: ");
                    scanf("%d", &d.age);
                    break;

                case 3:
                    printf("Enter new gender: ");
                    scanf("%9s", d.gender);
                    break;

                case 4:
                    printf("Enter new blood group: ");
                    scanf("%4s", d.bloodGroup);
                    normalizeBloodGroup(d.bloodGroup);
                    break;

                case 5:
                    printf("Enter new phone: ");
                    scanf("%19s", d.phone);
                    break;

                case 6:
                    printf("Enter new address: ");
                    clearInputBuffer();
                    fgets(d.address, sizeof(d.address), stdin);
                    removeNewline(d.address);
                    break;

                case 7:
                    printf("Enter availability (1=yes, 0=no): ");
                    scanf("%d", &d.available);
                    break;

                default:
                    printf("Invalid choice! No changes made.\n");
                    break;
                }
            }

            fprintf(temp, "%d|%s|%s|%d|%s|%s|%s|%s|%d\n",
                    d.donorId,
                    d.ownerUsername,
                    d.name,
                    d.age,
                    d.gender,
                    d.bloodGroup,
                    d.phone,
                    d.address,
                    d.available);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(DONORS_FILE);
    rename("data/temp_donors.txt", DONORS_FILE);

    if (found)
    {
        printf("Donor info updated successfully!\n");
    }
    else
    {
        printf("No donor info found for this user.\n");
    }
}

int hasDonorInfo(const char username[])
{
    return donorExistsByUsername(username);
}

void deleteOwnDonor(const char username[])
{
    FILE *fp = fopen(DONORS_FILE, "r");
    FILE *temp = fopen("data/temp_donors.txt", "w");
    Donor d;
    char line[500];
    int found = 0;
    char confirm;

    if (fp == NULL || temp == NULL)
    {
        printf("File error!\n");
        return;
    }

    printf("Are you sure? If you delete your donor info, your blood requests will also be deleted. (y/n): ");
    clearInputBuffer();
    scanf("%c", &confirm);

    if (confirm != 'y' && confirm != 'Y')
    {
        fclose(fp);
        fclose(temp);
        remove("data/temp_donors.txt");
        printf("Delete cancelled.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp))
    {
        if (parseDonorLine(line, &d))
        {
            if (strcmp(d.ownerUsername, username) == 0)
            {
                found = 1;
                continue;
            }

            fprintf(temp, "%d|%s|%s|%d|%s|%s|%s|%s|%d\n",
                    d.donorId,
                    d.ownerUsername,
                    d.name,
                    d.age,
                    d.gender,
                    d.bloodGroup,
                    d.phone,
                    d.address,
                    d.available);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(DONORS_FILE);
    rename("data/temp_donors.txt", DONORS_FILE);

    if (found)
    {
        deleteMyRequests(username);
        printf("Your donor info and all your requests were deleted successfully!\n");
    }
    else
    {
        printf("No donor info found for this user.\n");
    }
}

void deleteDonorById()
{
    FILE *fp = fopen(DONORS_FILE, "r");
    FILE *temp = fopen("data/temp_donors.txt", "w");
    Donor d;
    char line[500];
    int id, found = 0;

    if (fp == NULL || temp == NULL)
    {
        printf("File error!\n");
        return;
    }

    printf("Enter donor ID to delete: ");
    scanf("%d", &id);

    while (fgets(line, sizeof(line), fp))
    {
        if (parseDonorLine(line, &d))
        {
            if (d.donorId == id)
            {
                found = 1;
                continue;
            }

            fprintf(temp, "%d|%s|%s|%d|%s|%s|%s|%s|%d\n",
                    d.donorId,
                    d.ownerUsername,
                    d.name,
                    d.age,
                    d.gender,
                    d.bloodGroup,
                    d.phone,
                    d.address,
                    d.available);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(DONORS_FILE);
    rename("data/temp_donors.txt", DONORS_FILE);

    if (found)
    {
        printf("Donor deleted successfully!\n");
    }
    else
    {
        printf("Donor ID not found.\n");
    }
}