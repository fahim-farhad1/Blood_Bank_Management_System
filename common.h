#ifndef COMMON_H
#define COMMON_H

#define USERS_FILE "data/users.txt"
#define DONORS_FILE "data/donors.txt"
#define REQUESTS_FILE "data/requests.txt"

typedef struct {
    int id;
    char username[50];
    char password[50];
    char role[20];
} User;

typedef struct {
    int donorId;
    char ownerUsername[50];
    char name[100];
    int age;
    char gender[10];
    char bloodGroup[5];
    char phone[20];
    char address[150];
    int available;
} Donor;


typedef struct {
    int requestId;
    char requesterUsername[50];
    char patientName[100];
    char bloodGroup[5];
    int unitsNeeded;
    char hospital[150];
    char contact[20];
    char status[20];
} Request;
#endif