#include <stdio.h>
#include <string.h>
#include "auth.h"
#include "common.h"
#include "utils.h"

static int getNextUserId() {
    FILE *fp = fopen(USERS_FILE, "r");
    char line[300];
    User u;
    int lastId = 0;

    if (fp == NULL) {
        return 1;
    }

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d,%49[^,],%49[^,],%19[^\n]",
                   &u.id, u.username, u.password, u.role) == 4) {
            lastId = u.id;
        }
    }

    fclose(fp);
    return lastId + 1;
}

static int usernameExists(const char username[]) {
    FILE *fp = fopen(USERS_FILE, "r");
    char line[300];
    User u;

    if (fp == NULL) {
        return 0;
    }

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d,%49[^,],%49[^,],%19[^\n]",
                   &u.id, u.username, u.password, u.role) == 4) {
            if (strcmp(u.username, username) == 0) {
                fclose(fp);
                return 1;
            }
        }
    }

    fclose(fp);
    return 0;
}

int registerUser() {
    FILE *fp;
    User u;

    clearInputBuffer();

    printf("Enter username: ");
    scanf("%49s", u.username);

    if (usernameExists(u.username)) {
        printf("This username already exists! Try another username.\n");
        return 0;
    }

    printf("Enter password: ");
    scanf("%49s", u.password);

    u.id = getNextUserId();
    strcpy(u.role, "user");

    fp = fopen(USERS_FILE, "a");
    if (fp == NULL) {
        printf("Error opening users file!\n");
        return 0;
    }

    fprintf(fp, "%d,%s,%s,%s\n", u.id, u.username, u.password, u.role);
    fclose(fp);

    printf("Registration successful!\n");
    return 1;
}

int loginUser(char loggedInUsername[], char role[]) {
    FILE *fp = fopen(USERS_FILE, "r");
    char line[300];
    char username[50], password[50];
    User u;

    if (fp == NULL) {
        printf("Users file not found!\n");
        return 0;
    }

    clearInputBuffer();

    printf("Enter username: ");
    scanf("%49s", username);

    printf("Enter password: ");
    scanf("%49s", password);

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d,%49[^,],%49[^,],%19[^\n]",
                   &u.id, u.username, u.password, u.role) == 4) {
            if (strcmp(username, u.username) == 0 &&
                strcmp(password, u.password) == 0) {
                strcpy(loggedInUsername, u.username);
                strcpy(role, u.role);
                fclose(fp);
                return 1;
            }
        }
    }

    fclose(fp);
    return 0;
}