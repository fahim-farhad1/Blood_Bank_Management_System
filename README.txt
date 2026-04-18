Blood Bank Management System (Beginner Version)

Compile:
gcc main.c auth.c donor.c request.c admin.c user.c utils.c stock.c -o app

Run:
./app

Default admin:
username: admin
password: 1234

Files:
- data/users.txt
- data/donors.txt
- data/requests.txt

Notes:
- users.txt uses comma format.
- donors.txt and requests.txt use | format.
- After a user adds donor info, Add Donor menu is hidden.
- Then user sees Update My Donor Info and Delete My Donor Info.
- If user deletes donor info, that user's blood requests are also deleted.
