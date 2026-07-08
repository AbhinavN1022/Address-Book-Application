
/*
    Name : Abhinav N
    Date : 05/12/2025
    project name : AddressBook System

    Description    :
 *  This project implements the core functionalities of a Contact Management system
     It provides features to create, display, search, edit, delete,
     and store contact information. Each contact consists of a Name, Phone
     Number, and Email ID.

 *  The major functionalities included are:
       - create_contact()   : Adds a new contact to the address book
       - list_contacts()    : Displays all saved contacts
       - search_contacts()  : Searches for contacts by name, phone number, or email_id
       - edit_contact()     : Updates the details of an existing contact
       - delete_contact()   : Removes a selected contact from the list
       - save_contacts()    : Writes all contact data to a CSV file
       - load_file_data()   : Reads and loads contact data from a CSV file

 */

#include <stdio.h>
#include "contact.h"
/* Structure declaration */

int main()
{
    /* Variable and structre defintion */
    int option;
    AddressBook addressbook;
    addressbook.contact_count = 0;
    file_loading(&addressbook);

    // init_intitalization(&addressbook);
    printf("\n\n");
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║                                                              ║\n");
    printf("║                  📘  A D D R E S S   B O O K  📘             ║\n");
    printf("║                                                              ║\n");
    printf("╠══════════════════════════════════════════════════════════════╣\n");

    while (1)
    {

        printf("\n\n");
        printf("\t\t       ADDRESS BOOK MENU\n");
        printf("╠══════════════════════════════════════════════════════════════╣\n");
        printf("║   1. ➤ Add Contact                                           ║\n");
        printf("║   2. ➤ Search Contact                                        ║\n");
        printf("║   3. ➤ Edit Contact                                          ║\n");
        printf("║   4. ➤ Delete Contact                                        ║\n");
        printf("║   5. ➤ Display Contacts                                      ║\n");
        printf("║   6. ➤ Save Contacts                                         ║\n");
        printf("║   7. ➤ Exit                                                  ║\n");
        printf("╚══════════════════════════════════════════════════════════════╝\n");
        printf("👉 Enter your option: ");

        scanf("%d", &option);

        switch (option) /* Based on choosed option */
        {
        case 1:
        {
            create_contact(&addressbook);
            break;
        }

        case 2:
        {
            // printf("Search Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4. Exit\nEnter the option : "); /* Providing menu */
            search_contacts(&addressbook);
            break;
        }
        case 3:
            // printf("Edit Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : "); /* Providing menu */

            edit_contact(&addressbook);
            break;

        case 4:
        {
            // printf("Delete Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : "); /* Providing menu */

            delete_contact(&addressbook);
            break;
        }
        case 5:
        {
            printf("List Contacts:\n");
            list_contacts(&addressbook);
            break;
        }

        case 6:
            // printf("Saving contacts\n");
            save_contacts(&addressbook);
            break;

        case 7:
            save_contacts(&addressbook);
            printf("┌───────────────────────────┐\n");
            printf("│          \033[1;32m EXIT\033[0m            │\n");
            printf("└───────────────────────────┘\n");
            // SUCCESS(" Save and Exit...\n");
            return 0;

        default:
            printf("Invalid option \n");
            break;
        }
    }
    return 0;
}
