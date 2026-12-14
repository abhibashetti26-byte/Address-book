#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

static void readLine(const char *prompt, char *buffer, size_t size)
{
    size_t len;
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
}

static int readChoice(const char *prompt)
{
    char line[32], *end;
    long value;
    readLine(prompt, line, sizeof line);
    value = strtol(line, &end, 10);
    while (line[0] == '\0' || *end != '\0') {
        readLine("Please enter a number: ", line, sizeof line);
        value = strtol(line, &end, 10);
    }
    return (int)value;
}

static int sameText(const char *a, const char *b)
{
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++; b++;
    }
    return *a == '\0' && *b == '\0';
}

static int validName(const char *s)
{
    int hasLetter = 0;
    if (*s == '\0') return 0;
    for (; *s; s++) {
        if (isalpha((unsigned char)*s)) hasLetter = 1;
        else if (*s != ' ' && *s != '-' && *s != '\'') return 0;
    }
    return hasLetter;
}

static int validPhone(const char *s)
{
    int i;
    if (strlen(s) != 10) return 0;
    for (i = 0; s[i]; i++) if (!isdigit((unsigned char)s[i])) return 0;
    return 1;
}

static int validEmail(const char *s)
{
    const char *at = strchr(s, '@');
    const char *dot;
    if (at == NULL || at == s || strchr(at + 1, '@') != NULL) return 0;
    dot = strrchr(at + 1, '.');
    return dot != NULL && dot > at + 1 && dot[1] != '\0';
}

static int findByName(AddressBook *book, const char *name)
{
    int i, found = -1, matches = 0;
    for (i = 0; i < book->contactCount; i++) {
        if (sameText(book->contacts[i].name, name)) { found = i; matches++; }
    }
    return matches == 1 ? found : (matches > 1 ? -2 : -1);
}

static int findByPhone(AddressBook *book, const char *phone)
{
    int i;
    for (i = 0; i < book->contactCount; i++)
        if (strcmp(book->contacts[i].phone, phone) == 0) return i;
    return -1;
}

static int findByEmail(AddressBook *book, const char *email)
{
    int i;
    for (i = 0; i < book->contactCount; i++)
        if (sameText(book->contacts[i].email, email)) return i;
    return -1;
}

static void printContact(const Contact *c)
{
    printf("Name   : %s\nMobile : %s\nEmail  : %s\n", c->name, c->phone, c->email);
}

void initialize(AddressBook *addressBook)
{
    populateAddressBook(addressBook);
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook);
    exit(EXIT_SUCCESS);
}

void createContact(AddressBook *addressBook)
{
    Contact c;
    if (addressBook->contactCount >= MAX_CONTACTS) {
        printf("Address book is full. Maximum is %d contacts.\n", MAX_CONTACTS); return;
    }
    do { readLine("Enter name: ", c.name, sizeof c.name);
        if (!validName(c.name) || strchr(c.name, '|')) printf("Invalid name. Use letters, spaces, hyphen or apostrophe.\n");
    } while (!validName(c.name) || strchr(c.name, '|'));
    do { readLine("Enter 10-digit mobile number: ", c.phone, sizeof c.phone);
        if (!validPhone(c.phone)) printf("Enter exactly 10 digits.\n");
        else if (findByPhone(addressBook, c.phone) >= 0) printf("That mobile number already exists.\n");
    } while (!validPhone(c.phone) || findByPhone(addressBook, c.phone) >= 0);
    do { readLine("Enter email: ", c.email, sizeof c.email);
        if (!validEmail(c.email) || strchr(c.email, '|')) printf("Enter a valid email address.\n");
        else if (findByEmail(addressBook, c.email) >= 0) printf("That email already exists.\n");
    } while (!validEmail(c.email) || strchr(c.email, '|') || findByEmail(addressBook, c.email) >= 0);
    addressBook->contacts[addressBook->contactCount++] = c;
    printf("Contact created successfully.\n");
}

void searchContact(AddressBook *addressBook)
{
    int choice, index;
    char key[100];
    if (addressBook->contactCount == 0) { printf("No contacts to search.\n"); return; }
    printf("Search by:\n1. Name\n2. Mobile number\n3. Email\n");
    choice = readChoice("Enter your choice: ");
    if (choice == 1) {
        readLine("Enter full name: ", key, sizeof key);
        index = findByName(addressBook, key);
        if (index == -2) { printf("More than one contact has that name. Search by mobile number.\n"); return; }
    } else if (choice == 2) {
        readLine("Enter mobile number: ", key, sizeof key); index = findByPhone(addressBook, key);
    } else if (choice == 3) {
        readLine("Enter email: ", key, sizeof key); index = findByEmail(addressBook, key);
    } else { printf("Invalid choice.\n"); return; }
    if (index < 0) printf("Contact not found.\n"); else printContact(&addressBook->contacts[index]);
}

void editContact(AddressBook *addressBook)
{
    char key[100], value[100];
    int choice, index;
    if (addressBook->contactCount == 0) { printf("No contacts to edit.\n"); return; }
    printf("Find contact to edit by:\n1. Name\n2. Mobile number\n");
    choice = readChoice("Enter your choice: ");
    if (choice == 1) {
        readLine("Enter full name: ", key, sizeof key); index = findByName(addressBook, key);
        if (index == -2) { printf("Name is not unique. Search by mobile number.\n"); return; }
    } else if (choice == 2) {
        readLine("Enter mobile number: ", key, sizeof key); index = findByPhone(addressBook, key);
    } else { printf("Invalid choice.\n"); return; }
    if (index < 0) { printf("Contact not found.\n"); return; }
    printContact(&addressBook->contacts[index]);
    printf("Edit field:\n1. Name\n2. Mobile number\n3. Email\n");
    choice = readChoice("Enter your choice: ");
    if (choice == 1) {
        readLine("Enter new name: ", value, sizeof value);
        if (!validName(value) || strchr(value, '|')) { printf("Invalid name; no changes made.\n"); return; }
        strcpy(addressBook->contacts[index].name, value);
    } else if (choice == 2) {
        readLine("Enter new mobile number: ", value, sizeof value);
        if (!validPhone(value) || (findByPhone(addressBook, value) >= 0 && findByPhone(addressBook, value) != index)) { printf("Invalid or duplicate mobile; no changes made.\n"); return; }
        strcpy(addressBook->contacts[index].phone, value);
    } else if (choice == 3) {
        readLine("Enter new email: ", value, sizeof value);
        if (!validEmail(value) || strchr(value, '|') || (findByEmail(addressBook, value) >= 0 && findByEmail(addressBook, value) != index)) { printf("Invalid or duplicate email; no changes made.\n"); return; }
        strcpy(addressBook->contacts[index].email, value);
    } else { printf("Invalid choice.\n"); return; }
    printf("Contact updated successfully.\n");
}

void deleteContact(AddressBook *addressBook)
{
    char key[100], confirm[10];
    int choice, index, i;
    if (addressBook->contactCount == 0) { printf("No contacts to delete.\n"); return; }
    printf("Find contact to delete by:\n1. Name\n2. Mobile number\n3. Email\n");
    choice = readChoice("Enter your choice: ");
    if (choice == 1) {
        readLine("Enter full name: ", key, sizeof key); index = findByName(addressBook, key);
        if (index == -2) { printf("Name is not unique. Use mobile number.\n"); return; }
    } else if (choice == 2) {
        readLine("Enter mobile number: ", key, sizeof key); index = findByPhone(addressBook, key);
    } else if (choice == 3) {
        readLine("Enter email: ", key, sizeof key); index = findByEmail(addressBook, key);
    } else { printf("Invalid choice.\n"); return; }
    if (index < 0) { printf("Contact not found.\n"); return; }
    printContact(&addressBook->contacts[index]);
    readLine("Delete this contact? (Y/N): ", confirm, sizeof confirm);
    if (toupper((unsigned char)confirm[0]) != 'Y') { printf("Delete cancelled.\n"); return; }
    for (i = index; i < addressBook->contactCount - 1; i++)
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    addressBook->contactCount--;
    printf("Contact deleted. Choose Save and Exit to store the change permanently.\n");
}

void listContacts(AddressBook *addressBook)
{
    Contact sorted[MAX_CONTACTS], temp;
    int i, j, choice;
    if (addressBook->contactCount == 0) { printf("No contacts available.\n"); return; }
    printf("Sort contacts:\n1. A-Z\n2. Z-A\n3. Normal order\n");
    choice = readChoice("Enter your choice: ");
    if (choice < 1 || choice > 3) { printf("Invalid choice.\n"); return; }
    for (i = 0; i < addressBook->contactCount; i++) sorted[i] = addressBook->contacts[i];
    if (choice != 3) {
        for (i = 0; i < addressBook->contactCount - 1; i++) {
            for (j = 0; j < addressBook->contactCount - i - 1; j++) {
                int cmp = strcmp(sorted[j].name, sorted[j + 1].name);
                if ((choice == 1 && cmp > 0) || (choice == 2 && cmp < 0)) {
                    temp = sorted[j]; sorted[j] = sorted[j + 1]; sorted[j + 1] = temp;
                }
            }
        }
    }
    printf("\n%-25s | %-15s | %-30s\n", "Name", "Mobile", "Email");
    printf("--------------------------+-----------------+--------------------------------\n");
    for (i = 0; i < addressBook->contactCount; i++)
        printf("%-25s | %-15s | %-30s\n", sorted[i].name, sorted[i].phone, sorted[i].email);
}
