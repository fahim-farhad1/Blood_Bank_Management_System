#ifndef DONOR_H
#define DONOR_H

int hasDonorInfo(const char username[]);

void addDonor(const char username[]);
void viewAllDonors();
void searchDonorByBloodGroup();
void updateOwnDonor(const char username[]);
void deleteOwnDonor(const char username[]);
void deleteDonorById();

#endif