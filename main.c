#include <stdio.h>
#include "contact.h"

int main(void)
{
    int choice;
    AddressBook addressBook;
    initialize(&addressBook);
    printf("Loaded %d contact(s).\n", addressBook.contactCount);
    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n2. Search contact\n3. Edit contact\n");
        printf("4. Delete contact\n5. List all contacts\n6. Save and Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            int ch; while ((ch = getchar()) != '\n' && ch != EOF) { }
            choice = 0;
        } else {
            int ch; while ((ch = getchar()) != '\n' && ch != EOF) { }
        }
        switch (choice) {
            case 1: createContact(&addressBook); break;
            case 2: searchContact(&addressBook); break;
            case 3: editContact(&addressBook); break;
            case 4: deleteContact(&addressBook); break;
            case 5: listContacts(&addressBook); break;
            case 6: saveAndExit(&addressBook); break;
            default: printf("Invalid choice. Enter a number from 1 to 6.\n");
        }
    } while (choice != 6);
    return 0;
}
