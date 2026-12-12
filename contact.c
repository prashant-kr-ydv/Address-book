#include<stdio.h>
#include<string.h>
#include <ctype.h>
#include <stdlib.h>
#include "contact.h"

void listContacts(AddressBook *addressBook)
{
    printf("\nContacts:\n\n");

    printf("+-----+--------------------+--------------+--------------------------------+\n");
    printf("| SN  | NAME               | PHONE        | EMAIL                          |\n");
    printf("+-----+--------------------+--------------+--------------------------------+\n");

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("| %-3d | %-18s | %-12s | %-30s |\n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    printf("+-----+--------------------+--------------+--------------------------------+\n");
}
int validate_name(char *name)
{

    for(int i = 0; name[i] != '\0'; i++)
    {
        if(!(isalpha(name[i]) || isspace(name[i])))
        {
            return 0;
        }
    }

    return 1;
}
int name_present(AddressBook *addressBook,char *name)
{
   for(int i=0; i<addressBook->contactCount;i++)
   {
        if(strcasecmp(addressBook->contacts[i].name,name)==0)
        {
            return 1;
        }
        
    }
    return 0;
}
int phone_present(AddressBook *addressBook,char *phone)
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,phone)==0)
        {
            return 1;
        }
        
    }
    return 0;
}
int mail_present(AddressBook *addressBook,char *email)
{
    for(int i=0; i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,email)==0)
        {
            return 1;
        }
        
    }
    return 0;
}

int validate_phone(char *phone)
{
    int i;

    for(i = 0; phone[i] != '\0'; i++)
    {
        if(!(isdigit(phone[i])))
        {
            return 0;
        }
    }

    if(i != 10)
        return 0;

    return 1;
}

int validate_mail(char *email)
{
    int len = strlen(email);
    int at = -1;
    int dot = -1;


    for (int i = 0; i < len; i++)
    {
        if (isspace(email[i]))
            return 0;

        if (email[i] == '@')
        {
            if (at != -1)
                return 0;

            at = i;
        }
    }

    // @ must not be first or last
    if (at <= 0 || at == len - 1)
        return 0;

    // Find the last dot after @
    for (int i = at + 1; i < len; i++)
    {
        if (email[i] == '.')
            dot = i;
    }

    // Domain must contain a dot, with text before and after it
    if (dot <= at + 1 || dot == len - 1)
        return 0;

    // Reject consecutive dots
    for (int i = 1; i < len; i++)
    {
        if (email[i] == '.' && email[i - 1] == '.')
            return 0;
    }


    return 1;
}
void createContact(AddressBook *addressBook)
{
    if(addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Contact is full\n");
        return;
    }

    char tempname[30];
    char tempphone[11];
    char tempmail[30];

    while(1)
    {
        // Read name 
        printf("Enter the name: ");
        scanf(" %29[^\n]", tempname);
        if(name_present(addressBook,tempname)==1)
        {
            printf("Already Present");
            continue;
        }
        
        if(validate_name(tempname)== 0)
        {
            printf("Invalid name!\n");
            
            continue;
        }

        //Read phone 
        printf("Enter the Phone Number: ");
        scanf("%10s", tempphone);
        if(phone_present(addressBook,tempphone)==1)
        {
            printf("Already Present");
            continue;
        }

        if(validate_phone(tempphone) == 0)
        {
            printf("Invalid phone number!\n");
            continue;
        }

        //Read email 
        printf("Enter mail: ");
        scanf("%29s", tempmail);
        if(mail_present(addressBook,tempmail)==1)
        {
            printf("Already Present");
            continue;
        }

        if(validate_mail(tempmail) == 0)
        {
            printf("Invalid email!\n");
            continue;
        }

        //All inputs are valid 
        int index = addressBook->contactCount;

        strcpy(addressBook->contacts[index].name, tempname);
        strcpy(addressBook->contacts[index].phone, tempphone);
        strcpy(addressBook->contacts[index].email, tempmail);

        addressBook->contactCount++;

        printf("Contact added successfully.\n");

        break;
    }
    
}


int Searchbyname(AddressBook *addressBook, char *name)
{
    int found = 0;

    printf("\nSearch Results:\n\n");
    printf("+-----+--------------------+--------------+--------------------------------+\n");
    printf("| SN  | NAME               | PHONE        | EMAIL                          |\n");
    printf("+-----+--------------------+--------------+--------------------------------+\n");

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcasestr(addressBook->contacts[i].name, name) != NULL)
        {
            printf("| %-3d | %-18s | %-12s | %-30s |\n",
                   i + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);

            found = 1;
        }
    }

    if (found == 0)
    {
        printf("|          Contact not found.                                         |\n");
    }

    printf("+-----+--------------------+--------------+--------------------------------+\n");

    return found;
}
int Searchbyphone(AddressBook *addressBook, char *phone)
{
    int found = 0;

    printf("\nSearch Results:\n\n");
    printf("+-----+--------------------+--------------+--------------------------------+\n");
    printf("| SN  | NAME               | PHONE        | EMAIL                          |\n");
    printf("+-----+--------------------+--------------+--------------------------------+\n");

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strstr(addressBook->contacts[i].phone, phone) != NULL)
        {
            printf("| %-3d | %-18s | %-12s | %-30s |\n",
                   i + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);

            found = 1;
        }
    }

    if (found == 0)
    {
        printf("|     | Contact not found.                                  |\n");
    }

    printf("+-----+--------------------+--------------+--------------------------------+\n");

    return found;
}
int Searchbymail(AddressBook *addressBook, char *mail)
{
    int found = 0;

    printf("\n");
    printf("+-----+--------------------+--------------+--------------------------------+\n");
    printf("| SN  | NAME               | PHONE        | EMAIL                          |\n");
    printf("+-----+--------------------+--------------+--------------------------------+\n");

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].email, mail) == 0)
        {
            printf("| %-3d | %-18s | %-12s | %-30s |\n",
                   i + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);

            found = 1;
        }
    }

    printf("+-----+--------------------+--------------+--------------------------------+\n");

    if (found == 0)
    {
        printf("Contact not found.\n");
    }

    return found;
}


void searchContact(AddressBook *addressBook)
{
    int searchChoice;
    char strname[30];
    char strphone[11];
    char strmail[50];
    while (1)
    {
        printf("\n+----------------------------------+\n");
        printf("|        SEARCH CONTACT            |\n");
        printf("+----------------------------------+\n");
        printf("| 1. Search by Name                |\n");
        printf("| 2. Search by Phone               |\n");
        printf("| 3. Search by Email               |\n");
        printf("| 4. Exit                          |\n");
        printf("+----------------------------------+\n");
        printf("Enter your choice: ");
        scanf("%d",&searchChoice);

        switch(searchChoice)
        {
            case 1:
            printf("Enter the Name : ");
            scanf(" %29[^\n]",strname);
            Searchbyname(addressBook,strname);
            break;
            case 2 :
            printf("Enter by Phone : ");
            scanf("%10s",strphone);
            Searchbyphone(addressBook,strphone);
            break;
            case 3:
            printf("Enter by mail : ");
            scanf("%49s",strmail);
            Searchbymail(addressBook,strmail);
            break;
            case 4:
            return;
            default :
            printf("Invalid Choice");

        }

    }

}


void editContact(AddressBook *addressBook)
{
    char name[30];
    char newName[30];
    char newPhone[11];
    char newEmail[50];
    int index = -1;
    int editChoice;

    printf("Enter the name of the contact to edit: ");
    scanf(" %29[^\n]", name);

    // Step 1: Find the exact contact
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcasecmp(addressBook->contacts[i].name, name) == 0)
        {
            index = i;
            break;
        }
    }

    // Step 2: Check whether the contact exists
    if (index == -1)
    {
        printf("Contact not found.\n");
        return;
    }

    printf("\nContact found!\n");
    printf("Name  : %s\n", addressBook->contacts[index].name);
    printf("Phone : %s\n", addressBook->contacts[index].phone);
    printf("Email : %s\n", addressBook->contacts[index].email);

    // Step 3: Display the edit menu
    printf("\n+----------------------------------+\n");
    printf("|       SELECT FIELD TO EDIT       |\n");
    printf("+----------------------------------+\n");
    printf("| 1. Name                          |\n");
    printf("| 2. Phone                         |\n");
    printf("| 3. Email                         |\n");
    printf("| 4. Exit                          |\n");
    printf("+----------------------------------+\n");

    printf("Enter choice: ");
    scanf("%d", &editChoice);

    switch (editChoice)
    {
        case 1:
            printf("Enter new name: ");
            scanf(" %29[^\n]", newName);

            if (!validate_name(newName))
            {
                printf("Invalid name.\n");
                return;
            }

            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (i != index &&
                    strcasecmp(addressBook->contacts[i].name, newName) == 0)
                {
                    printf("Name already exists.\n");
                    return;
                }
            }

            strcpy(addressBook->contacts[index].name, newName);
            printf("Name updated successfully.\n");
            break;

        case 2:
            printf("Enter new phone: ");
            scanf("%10s", newPhone);

            if (!validate_phone(newPhone))
            {
                printf("Invalid phone number. Enter 10 digits.\n");
                return;
            }

            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (i != index &&
                    strcmp(addressBook->contacts[i].phone, newPhone) == 0)
                {
                    printf("Phone number already exists.\n");
                    return;
                }
            }

            strcpy(addressBook->contacts[index].phone, newPhone);
            printf("Phone updated successfully.\n");
            break;

        case 3:
            printf("Enter new email: ");
            scanf("%49s", newEmail);

            if (!validate_mail(newEmail))
            {
                printf("Invalid email.\n");
                return;
            }

            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (i != index &&
                    strcmp(addressBook->contacts[i].email, newEmail) == 0)
                {
                    printf("Email already exists.\n");
                    return;
                }
            }

            strcpy(addressBook->contacts[index].email, newEmail);
            printf("Email updated successfully.\n");
            break;

        case 4:
            return;

        default:
            printf("Invalid choice.\n");
    }
}

void deleteContact(AddressBook *addressBook)
{
    char user_input[50];
    int index = -1;

    printf("Enter the name to delete: ");
    scanf(" %49[^\n]", user_input);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcasecmp(addressBook->contacts[i].name, user_input) == 0)
        {
            index = i;
            break;
        }
    }

    if (index != -1)
    {
        for (int j = index; j < addressBook->contactCount - 1; j++)
        {
            addressBook->contacts[j] = addressBook->contacts[j + 1];
        }

        addressBook->contactCount--;
        printf("Contact deleted successfully.\n");
    }
    else
    {
        printf("Contact not found.\n");
    }
}

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp;
    int i;

    /* Open the contacts file in write mode. */
    fp = fopen("contacts.txt", "w");

    /* Check whether the file was opened successfully. */
    if(fp == NULL)
    {
        printf("Unable to open file.\n");
        return;
    }

    /* Write each contact in C in txt file*/
    for(i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    /* Close the file after saving all contacts. */
    fclose(fp);

    printf("Contacts saved successfully.\n");
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp;
    int i;

    /* Open the contacts file in read mode. */
    fp = fopen("contacts.txt", "r");

    /* Check whether the file exists. */
    if (fp == NULL)
    {
        printf("No existing contact file found.\n");
        addressBook->contactCount = 0;
        return;
    }

    /* Reset contact count before loading. */
    addressBook->contactCount = 0;

    /* Read contacts until the end of the file. */
    while (addressBook->contactCount < MAX_CONTACTS)
    {
        i = addressBook->contactCount;

        if (fscanf(fp, "%49[^,],%19[^,],%49[^\n]\n",
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email) != 3)
        {
            break;
        }

        addressBook->contactCount++;
    }

    /* Close the file after loading. */
    fclose(fp);

    printf("%d contacts loaded successfully.\n",
           addressBook->contactCount);
}
void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook);

}
void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save all contacts before exiting the program.
    exit(EXIT_SUCCESS);  // Terminate the program successfully.
}

       
                    
        
      
    
    
    

