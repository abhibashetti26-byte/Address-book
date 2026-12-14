#include <stdio.h>
#include <string.h>
#include "file.h"

#define DATA_FILE "contacts.txt"

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp = fopen(DATA_FILE, "w");
    int i;
    if (fp == NULL) {
        printf("Error: could not open %s for saving.\n", DATA_FILE);
        return;
    }
    for (i = 0; i < addressBook->contactCount; i++) {
        /* The pipe character is the separator, so input fields must not contain it. */
        fprintf(fp, "%s|%s|%s\n", addressBook->contacts[i].name,
                addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
    fclose(fp);
    printf("Saved %d contact(s) to %s.\n", addressBook->contactCount, DATA_FILE);
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp = fopen(DATA_FILE, "r");
    char line[160];
    addressBook->contactCount = 0;
    if (fp == NULL) {
        /* First run: no file exists yet. This is normal. */
        return;
    }
    while (addressBook->contactCount < MAX_CONTACTS && fgets(line, sizeof line, fp) != NULL) {
        Contact c;
        char *name = strtok(line, "|\r\n");
        char *phone = strtok(NULL, "|\r\n");
        char *email = strtok(NULL, "|\r\n");
        if (name != NULL && phone != NULL && email != NULL &&
            strlen(name) < sizeof c.name && strlen(phone) < sizeof c.phone &&
            strlen(email) < sizeof c.email) {
            strcpy(c.name, name);
            strcpy(c.phone, phone);
            strcpy(c.email, email);
            addressBook->contacts[addressBook->contactCount++] = c;
        }
    }
    fclose(fp);
}
