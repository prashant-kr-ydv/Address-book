#include <stdio.h>
#include "contact.h"

int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    while(1)
    {
        printf("\n+----------------------------------+\n");
        printf("|         ADDRESS BOOK MENU        |\n");
        printf("+----------------------------------+\n");
        printf("| 1. Create Contact                |\n");
        printf("| 2. Search Contact                |\n");
        printf("| 3. Edit Contact                  |\n");
        printf("| 4. Delete Contact                |\n");
        printf("| 5. List All Contacts             |\n");
        printf("| 6. Exit                          |\n");
        printf("+----------------------------------+\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                 createContact(&addressBook);
                break;
            case 2:
                 searchContact(&addressBook);
                break;
            case 3:
                 editContact(&addressBook);
                break;
            case 4:
                 deleteContact(&addressBook);
                break;
            case 5:
                listContacts(&addressBook);
                break;
            case 6:
                printf("Saving and Exiting...\n");
                saveAndExit(&addressBook);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    
    return 0;
}
