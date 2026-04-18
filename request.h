#ifndef REQUEST_H
#define REQUEST_H

void addRequest(const char username[]);
void viewAllRequests();
void viewMyRequests(const char username[]);
void updateRequestStatus();
void deleteRequestById();
void deleteMyRequests(const char username[]);

#endif