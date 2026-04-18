#include <stdio.h>
#include <string.h>
#include "request.h"
#include "common.h"
#include "utils.h"
#include "request.h"

static int parseRequestLine(const char line[], Request *r)
{
    return sscanf(line, "%d|%49[^|]|%99[^|]|%4[^|]|%d|%149[^|]|%19[^|]|%19[^\n]",
                  &r->requestId,
                  r->requesterUsername,
                  r->patientName,
                  r->bloodGroup,
                  &r->unitsNeeded,
                  r->hospital,
                  r->contact,
                  r->status) == 8;
}

static int getNextRequestId()
{
    FILE *fp = fopen(REQUESTS_FILE, "r");
    Request r;
    char line[500];
    int lastId = 0;

    if (fp == NULL)
    {
        return 1;
    }

    while (fgets(line, sizeof(line), fp))
    {
        if (parseRequestLine(line, &r))
        {
            lastId = r.requestId;
        }
    }

    fclose(fp);
    return lastId + 1;
}

void addRequest(const char username[])
{
    FILE *fp = fopen(REQUESTS_FILE, "a");
    Request r;

    if (fp == NULL)
    {
        printf("Error opening requests file!\n");
        return;
    }

    r.requestId = getNextRequestId();
    strcpy(r.requesterUsername, username);

    printf("Enter patient name: ");
    clearInputBuffer();
    fgets(r.patientName, sizeof(r.patientName), stdin);
    removeNewline(r.patientName);

    printf("Enter blood group needed: ");
    scanf("%4s", r.bloodGroup);

    printf("Enter units needed: ");
    scanf("%d", &r.unitsNeeded);

    printf("Enter hospital name: ");
    clearInputBuffer();
    fgets(r.hospital, sizeof(r.hospital), stdin);
    removeNewline(r.hospital);

    printf("Enter contact number: ");
    scanf("%19s", r.contact);

    strcpy(r.status, "pending");

    fprintf(fp, "%d|%s|%s|%s|%d|%s|%s|%s\n",
            r.requestId,
            r.requesterUsername,
            r.patientName,
            r.bloodGroup,
            r.unitsNeeded,
            r.hospital,
            r.contact,
            r.status);

    fclose(fp);
    printf("Blood request added successfully!\n");
}

void viewMyRequests(const char username[])
{
    FILE *fp = fopen(REQUESTS_FILE, "r");
    Request r;
    char line[500];
    int found = 0;

    if (fp == NULL)
    {
        printf("No requests file found!\n");
        return;
    }

    printf("\n--- My Requests ---\n");

    while (fgets(line, sizeof(line), fp))
    {
        if (parseRequestLine(line, &r))
        {
            if (strcmp(r.requesterUsername, username) == 0)
            {
                found = 1;
                printf("ID: %d | Patient: %s | Blood: %s | Units: %d | Hospital: %s | Contact: %s | Status: %s\n",
                       r.requestId, r.patientName, r.bloodGroup, r.unitsNeeded,
                       r.hospital, r.contact, r.status);
            }
        }
    }

    if (!found)
    {
        printf("You have no requests.\n");
    }

    fclose(fp);
}

void viewAllRequests()
{
    FILE *fp = fopen(REQUESTS_FILE, "r");
    Request r;
    char line[500];
    int found = 0;

    if (fp == NULL)
    {
        printf("No requests file found!\n");
        return;
    }

    printf("\n--- All Blood Requests ---\n");

    while (fgets(line, sizeof(line), fp))
    {
        if (parseRequestLine(line, &r))
        {
            found = 1;
            printf("ID: %d | User: %s | Patient: %s | Blood: %s | Units: %d | Hospital: %s | Contact: %s | Status: %s\n",
                   r.requestId, r.requesterUsername, r.patientName, r.bloodGroup,
                   r.unitsNeeded, r.hospital, r.contact, r.status);
        }
    }

    if (!found)
    {
        printf("No requests found.\n");
    }

    fclose(fp);
}


void updateRequestStatus()
{
    FILE *fp = fopen(REQUESTS_FILE, "r");
    FILE *temp = fopen("data/temp_requests.txt", "w");
    Request r;
    char line[500];
    int id, found = 0;
    int choice;

    if (fp == NULL || temp == NULL)
    {
        printf("File error!\n");
        return;
    }

    printf("Enter request ID to update status: ");
    scanf("%d", &id);

    while (fgets(line, sizeof(line), fp))
    {
        if (sscanf(line, "%d|%49[^|]|%99[^|]|%4[^|]|%d|%149[^|]|%19[^|]|%19[^\n]",
                   &r.requestId,
                   r.requesterUsername,
                   r.patientName,
                   r.bloodGroup,
                   &r.unitsNeeded,
                   r.hospital,
                   r.contact,
                   r.status) == 8)
        {
            if (r.requestId == id)
            {
                found = 1;

                printf("\nCurrent status: %s\n", r.status);
                printf("Choose new status:\n");
                printf("1. Pending\n");
                printf("2. Approved\n");
                printf("3. Rejected\n");
                printf("4. Completed\n");
                printf("Enter choice: ");
                scanf("%d", &choice);

                switch (choice)
                {
                case 1:
                    strcpy(r.status, "pending");
                    break;
                case 2:
                    strcpy(r.status, "approved");
                    break;
                case 3:
                    strcpy(r.status, "rejected");
                    break;
                case 4:
                    strcpy(r.status, "completed");
                    break;
                default:
                    printf("Invalid choice! Status unchanged.\n");
                    break;
                }
            }

            fprintf(temp, "%d|%s|%s|%s|%d|%s|%s|%s\n",
                    r.requestId,
                    r.requesterUsername,
                    r.patientName,
                    r.bloodGroup,
                    r.unitsNeeded,
                    r.hospital,
                    r.contact,
                    r.status);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(REQUESTS_FILE);
    rename("data/temp_requests.txt", REQUESTS_FILE);

    if (found)
    {
        printf("Request status updated successfully!\n");
    }
    else
    {
        printf("Request ID not found.\n");
    }
}


void deleteMyRequests(const char username[])
{
    FILE *fp = fopen(REQUESTS_FILE, "r");
    FILE *temp = fopen("data/temp_requests.txt", "w");
    Request r;
    char line[500];

    if (fp == NULL || temp == NULL)
    {
        return;
    }

    while (fgets(line, sizeof(line), fp))
    {
        if (sscanf(line, "%d|%49[^|]|%99[^|]|%4[^|]|%d|%149[^|]|%19[^|]|%19[^\n]",
                   &r.requestId,
                   r.requesterUsername,
                   r.patientName,
                   r.bloodGroup,
                   &r.unitsNeeded,
                   r.hospital,
                   r.contact,
                   r.status) == 8)
        {
            if (strcmp(r.requesterUsername, username) == 0)
            {
                continue;
            }

            fprintf(temp, "%d|%s|%s|%s|%d|%s|%s|%s\n",
                    r.requestId,
                    r.requesterUsername,
                    r.patientName,
                    r.bloodGroup,
                    r.unitsNeeded,
                    r.hospital,
                    r.contact,
                    r.status);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(REQUESTS_FILE);
    rename("data/temp_requests.txt", REQUESTS_FILE);
}

void deleteRequestById()
{
    FILE *fp = fopen(REQUESTS_FILE, "r");
    FILE *temp = fopen("data/temp_requests.txt", "w");
    Request r;
    char line[500];
    int id, found = 0;

    if (fp == NULL || temp == NULL)
    {
        printf("File error!\n");
        return;
    }

    printf("Enter request ID to delete: ");
    scanf("%d", &id);

    while (fgets(line, sizeof(line), fp))
    {
        if (sscanf(line, "%d|%49[^|]|%99[^|]|%4[^|]|%d|%149[^|]|%19[^|]|%19[^\n]",
                   &r.requestId,
                   r.requesterUsername,
                   r.patientName,
                   r.bloodGroup,
                   &r.unitsNeeded,
                   r.hospital,
                   r.contact,
                   r.status) == 8)
        {
            if (r.requestId == id)
            {
                found = 1;
                continue;
            }

            fprintf(temp, "%d|%s|%s|%s|%d|%s|%s|%s\n",
                    r.requestId,
                    r.requesterUsername,
                    r.patientName,
                    r.bloodGroup,
                    r.unitsNeeded,
                    r.hospital,
                    r.contact,
                    r.status);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(REQUESTS_FILE);
    rename("data/temp_requests.txt", REQUESTS_FILE);

    if (found)
    {
        printf("Request deleted successfully!\n");
    }
    else
    {
        printf("Request ID not found.\n");
    }
}