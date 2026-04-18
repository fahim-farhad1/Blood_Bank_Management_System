#include <stdio.h>
#include <string.h>
#include "stock.h"

#define STOCK_FILE "data/stock.txt"

void addStock()
{
    FILE *fp = fopen(STOCK_FILE, "r");
    FILE *temp = fopen("data/temp_stock.txt", "w");

    char bloodGroup[5], bg[5];
    int units, existingUnits;
    char line[100];
    int found = 0;

    if (temp == NULL)
    {
        printf("File error!\n");
        return;
    }

    printf("Enter blood group: ");
    scanf("%4s", bloodGroup);

    printf("Enter units: ");
    scanf("%d", &units);

    if (fp != NULL)
    {
        while (fgets(line, sizeof(line), fp))
        {
            if (sscanf(line, "%4[^|]|%d", bg, &existingUnits) == 2)
            {
                if (strcmp(bg, bloodGroup) == 0)
                {
                    existingUnits += units;
                    found = 1;
                }

                fprintf(temp, "%s|%d\n", bg, existingUnits);
            }
        }
        fclose(fp);
    }

    if (!found)
    {
        fprintf(temp, "%s|%d\n", bloodGroup, units);
    }

    fclose(temp);

    remove(STOCK_FILE);
    rename("data/temp_stock.txt", STOCK_FILE);

    printf("Stock updated successfully!\n");
}
#include "common.h"

#define DONORS_FILE "data/donors.txt"

void viewStock()
{
    FILE *fp = fopen(STOCK_FILE, "r");
    FILE *df = fopen(DONORS_FILE, "r");

    char bloodGroup[5], bg[5];
    int units, donorCount;
    char line[200];
    int found = 0;

    printf("\n--- Blood Stock ---\n");

    if (fp != NULL)
    {
        while (fgets(line, sizeof(line), fp))
        {
            if (sscanf(line, "%4[^|]|%d", bloodGroup, &units) == 2)
            {
                donorCount = 0;

                if (df != NULL)
                {
                    rewind(df);

                    while (fgets(line, sizeof(line), df))
                    {
                        Donor d;

                        if (sscanf(line, "%d|%49[^|]|%99[^|]|%d|%9[^|]|%4[^|]|%19[^|]|%149[^|]|%d",
                                   &d.donorId,
                                   d.ownerUsername,
                                   d.name,
                                   &d.age,
                                   d.gender,
                                   d.bloodGroup,
                                   d.phone,
                                   d.address,
                                   &d.available) == 9)
                        {
                            if (strcmp(d.bloodGroup, bloodGroup) == 0 && d.available == 1)
                            {
                                donorCount++;
                            }
                        }
                    }
                }

                printf("Blood Group: %s | Units: %d | Donors Available: %d | Total: %d\n",
                       bloodGroup,
                       units,
                       donorCount,
                       units + donorCount);

                found = 1;
            }
        }
    }

    if (!found)
    {
        printf("No stock found.\n");
    }

    if (fp != NULL) fclose(fp);
    if (df != NULL) fclose(df);
}