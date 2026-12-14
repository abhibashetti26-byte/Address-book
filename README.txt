ADDRESS BOOK IN C - COMPLETED STARTER PROJECT

Files:
main.c       menu and program entry point
contact.c    create, search, edit, delete, list and validation functions
contact.h    Contact and AddressBook structures and declarations
file.c       save/load contacts from contacts.txt
file.h       file handling declarations
populate.c   initializes an empty address book on first run
populate.h   declaration for initialization helper
contacts.txt data file (created/updated when Save and Exit is selected)

Compile from this folder:
gcc -std=c11 -Wall -Wextra -pedantic main.c contact.c file.c populate.c -o address_book

Run on Linux/WSL:
./address_book

Run on Windows with GCC:
address_book.exe

Important: This starter's provided Contact structure has name, phone, and email only. Add an address field if your instructor's rubric requires postal address.
