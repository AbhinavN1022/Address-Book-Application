#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"

/* Function definitions */
// void init_intitalization(AddressBook *addressbook)
// {
// }
int valid_name(char *name)
{
    for (int i = 0; name[i] != '\0'; i++)
    {
        if (isalpha(name[i]) || name[i] == ' ') // Name contains only alphabetic characters and spaces
        {
        }
        else
        {
            ERROR("Name should contain only alphabets and spaces ! Try again.\n");
            return 0;
        }
    }
    return 1;
}
int valid_mobile_number(char *mob)
{
    int len = strlen(mob); // Find the length of mobile number

    for (int i = 0; i < len; i++)
    {
        if (isdigit(mob[i])) // Mobile number only contains digits
        {
        }
        else
        {
            ERROR("Mobile number should contain only numbers! Try again.\n");
            return 0;
        }
    }
    if (len > 10)
    {
        ERROR("Mobile number should only have 10 digits/ Try again.\n");
        return 0;
    }
    if (len < 10)
    {
        ERROR("Mobile number must have 10 digits/ Try again.\n");
        return 0;
    }
    if (mob[0] < '6')
    {
        ERROR("First number of Mobile number should be in range of 6 to 9! Try again.\n");
        return 0;
    }
    return 1;
}
int valid_mail_id(char *mail_id)
{
    int len = strlen(mail_id);  //Find the length of mail_id

    int at_count = 0, dot_count = 0, at_pos = -1, dot_pos = -1; //variables declaration
    for (int i = 0; i < len; i++)
    {
        if (mail_id[i] >= 'a' && mail_id[i] <= 'z' || mail_id[i] == '@' || mail_id[i] == '.' || mail_id[i] >= '0' && mail_id[i] <= '9')
        {
            if (mail_id[i] == '@')
            {
                at_count++;   //Count the  @ 
                at_pos = i;   //Find the @ position
            }
            if (mail_id[i] == '.')
            {
                dot_count++;  //Count the (.)
                dot_pos = i;  //Find the (.) position
            }
        }
        else
        {
            ERROR("Mail Id should only contain '@' symbol, full stop (•), numbers and lowercase letters! Try again.\n");
            return 0;
        }
    }
    if (dot_pos == 0)
    {
        ERROR("Mail id do not start with (.) ! Try again.\n");
        return 0;
    }
    if (at_pos == 0)
    {
        ERROR("Mail id do not start with @ ! Try again.\n");
        return 0;
    }
    if (at_count < 1)
    {
        ERROR("@ symbol is missing ! Try again.\n");
        return 0;
    }
    if (at_count > 1)
    {
        ERROR("Only One @ symbol must be present ! Try again.\n");
        return 0;
    }
    if (dot_count < 1)
    {
        ERROR("(.) symbol is missing ! Try again.\n");
        return 0;
    }
    if (dot_count > 1)
    {
        ERROR("Only  One (.) symbol must be present ! Try again.\n");
        return 0;
    }
    if (at_pos > dot_pos)
    {
        ERROR("(.) symbol must be present after @ symbol ! Try again.\n");
        return 0;
    }
    int count = 0;
    for (int i = 0; i < at_pos; i++)   //Run the loop upto @ position 
    {
        if (mail_id[i] >= 'a' && mail_id[i] <= 'z')
        {
            count++;  
        }
    }
    if (count == 0)
    {
        ERROR("There must be some characters present before @ ! Try again.\n");
        return 0;
    }
    if (dot_pos < at_pos + 2)
    {
        ERROR("There must be some characters betweem @ and (.) ! Try again.\n");
        return 0;
    }
    for (int i = at_pos + 1; i < dot_pos; i++)
    {
        if (mail_id[i] >= 'a' && mail_id[i] <= 'z')
        {
        }
        else
        {
            ERROR("There must be only lowercase letters between @ and (.) ! Try again.\n");
            return 0;
        }
    }

    int c = 0;
    for (int i = dot_pos + 1; i < len; i++)
    {
        if (mail_id[i] >= 'a' && mail_id[i] <= 'z')
        {
            c++;
        }

        else
        {
            ERROR("There must be lower case letter after (.) ! Try again.\n");
            return 0;
        }
    }
    if (c < 2)
    {
        ERROR("There should be atleat two characters will present after (.) ! Try again.\n");
        return 0;
    }
    return 1;
}
int name_search(AddressBook *addressbook)
{
    int flag = 0, c = 0, j = 0;  //Declaring variables
    int p;
    int arr[10];
    char name[20];
    getchar();
    printf("Enter the name: ");
    scanf("%[^\n]", name);

    for (int i = 0; i < addressbook->contact_count; i++)
    {
        //Checking the entered name is present or not
        if (strcmp(addressbook->contact_details[i].Name, name) == 0)
        {
            c++;   //Count the same name
            arr[j] = i; //Storing the same name index into an array
            j++;   //increment the array size
        }
    }

    if (c == 0)
    {
        // ERROR("Contact Not Found\n");
        printf("╭──────────────────────────╮\n");
        printf("│   \033[1;31mCONTACT NOT FOUND\033[0m      │\n");
        printf("╰──────────────────────────╯\n");
        return -1;
    }
    else if (c > 1)
    {
        //print the multiple contacts
        WARNING("Multiple Contacts Found\n");

        printf("================================================================================================================\n");
        printf("+-------+----------------------+----------------------+------------------------------+\n");
        printf("| %-5s | %-20s | %-20s | %-28s |\n",
               "SL.NO", "NAME", "MOBILE NUMBER", "EMAIL ID");
        printf("+-------+----------------------+----------------------+------------------------------+\n");
        

        for (int i = 0; i < c; i++)
        {
            printf("| %-5d | %-20s | %-20s | %-28s |\n",
                   i + 1,
                   addressbook->contact_details[arr[i]].Name, addressbook->contact_details[arr[i]].Mobile_number, addressbook->contact_details[arr[i]].Mail_ID);

            printf("+-------+----------------------+----------------------+------------------------------+\n");
        }

        printf("================================================================================================================\n");

        while (1)
        {
            int x;
            BLUE("Which Contact do you want:");
            scanf("%d", &x);
            getchar();
            for (int i = 0; i < c; i++)
            {
                if (i == x - 1)
                {
                    p = arr[i];
                    flag = 1;
                    break;
                }
            }
            if (flag == 1)
            {
                // SUCCESS(":: Contact Found ::\n");
                printf("╭──────────────────────────╮\n");
                printf("│     \033[1;32mCONTACT FOUND\033[0m        │\n");
                printf("╰──────────────────────────╯\n");

                printf("===============================================================\n");
                printf("+----------------------+----------------------+------------------------------+\n");
                printf("| %-20s | %-20s | %-28s |\n",
                       "NAME", "MOBILE NUMBER", "EMAIL ID");
                printf("+----------------------+----------------------+------------------------------+\n");

                printf("| %-20s | %-20s | %-28s |\n",
                       addressbook->contact_details[p].Name,
                       addressbook->contact_details[p].Mobile_number,
                       addressbook->contact_details[p].Mail_ID);

                printf("+----------------------+----------------------+------------------------------+\n");
                printf("===============================================================\n");

                return p;  //Returning the index of name
            }
            else
            {
                ERROR("Invalid input !Try again\n.");
                return -1;
            }
        }
    }
    else
    {
        p = arr[0];  //if there is no dupilcate names,store the 0th index to a variable
        // SUCCESS(":: Contact Found ::\n");
        printf("╭──────────────────────────╮\n");
        printf("│     \033[1;32mCONTACT FOUND\033[0m        │\n");
        printf("╰──────────────────────────╯\n");

        printf("===============================================================\n");
        printf("+----------------------+----------------------+------------------------------+\n");
        printf("| %-20s | %-20s | %-28s |\n",
               "NAME", "MOBILE NUMBER", "EMAIL ID");
        printf("+----------------------+----------------------+------------------------------+\n");

        printf("| %-20s | %-20s | %-28s |\n",
               addressbook->contact_details[p].Name,
               addressbook->contact_details[p].Mobile_number,
               addressbook->contact_details[p].Mail_ID);

        printf("+----------------------+----------------------+------------------------------+\n");
        printf("===============================================================\n");

        return p;  //Returning the index of name
    }
}
int mobile_search(AddressBook *addressbook)

{
    int flag = 0, found = 0;  //Declaring the variables
    char mob[11];
    printf("Enter the mobile number: ");
    scanf("%s", mob);
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        //Checking the entered number is persent or not
        if (strcmp(addressbook->contact_details[i].Mobile_number, mob) == 0)
        {
            flag = 1;
            found = i;  //if the mobile number is present, storing to an another variable
        }
    }
    if (flag == 0)
    {
        // ERROR("::Contact Not Found::\n");
        printf("╭──────────────────────────╮\n");
        printf("│   \033[1;31mCONTACT NOT FOUND\033[0m      │\n");
        printf("╰──────────────────────────╯\n");
        return -1;
    }
    else
    {
        // SUCCESS(":: Contact Found ::\n");
        printf("╭──────────────────────────╮\n");
        printf("│     \033[1;32mCONTACT FOUND\033[0m        │\n");
        printf("╰──────────────────────────╯\n");

        printf("===============================================================\n");
        printf("+----------------------+----------------------+------------------------------+\n");
        printf("| %-20s | %-20s | %-28s |\n",
               "NAME", "MOBILE NUMBER", "EMAIL ID");
        printf("+----------------------+----------------------+------------------------------+\n");

        printf("| %-20s | %-20s | %-28s |\n",
               addressbook->contact_details[found].Name,
               addressbook->contact_details[found].Mobile_number,
               addressbook->contact_details[found].Mail_ID);

        printf("+----------------------+----------------------+------------------------------+\n");
        printf("===============================================================\n");

        return found;  //Returing the index of mobile number
    }
}
int mail_search(AddressBook *addressbook)
{
    int flag = 0, found = 0;
    char mail[32];
    printf("Enter the Mail.id: ");
    scanf("%s", mail);
    
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        //Checking the enetered mail id is present or not
        if (strcmp(addressbook->contact_details[i].Mail_ID, mail) == 0)
        {
            flag = 1;
            found = i;  //if the mobile mail id is present, storing to an another variable
        }
    }
    if (flag == 0)
    {
        // ERROR("::Contact Not Found::\n");
        printf("╭──────────────────────────╮\n");
        printf("│   \033[1;31mCONTACT NOT FOUND\033[0m      │\n");
        printf("╰──────────────────────────╯\n");
        return -1;
    }
    else
    {
        printf("╭──────────────────────────╮\n");
        printf("│     \033[1;32mCONTACT FOUND\033[0m        │\n");
        printf("╰──────────────────────────╯\n");

        printf("===============================================================\n");
        printf("+----------------------+----------------------+------------------------------+\n");
        printf("| %-20s | %-20s | %-28s |\n",
               "NAME", "MOBILE NUMBER", "EMAIL ID");
        printf("+----------------------+----------------------+------------------------------+\n");

        printf("| %-20s | %-20s | %-28s |\n",
               addressbook->contact_details[found].Name,
               addressbook->contact_details[found].Mobile_number,
               addressbook->contact_details[found].Mail_ID);

        printf("+----------------------+----------------------+------------------------------+\n");
        printf("===============================================================\n");

        return found;    //Returing the index of mail id
    }
}
int create_contact(AddressBook *addressbook)
{

    int i = 1;
    while (i)
    {
        //Variable declaration
        char name[20];
        char mob[11];
        char mail_id[32];
        while (1)
        {
            getchar();
            printf("Enter the name: ");
            scanf("%[^\n]", name);  //add the name
            if (valid_name(name))  //Checking the name is valid or not
            {
                strcpy(addressbook->contact_details[addressbook->contact_count].Name, name); //if the name is valid,storing to the structure
                break;
            }
        }
        while (1)
        {
            getchar();
            printf("Enter the mobile number: ");
            scanf("%s", mob);  //add mobile number
            if (valid_mobile_number(mob))  //Checking the mobile number is valid or not
            {
                int dup = 0;
                for (int i = 0; i < addressbook->contact_count; i++)
                {
                    if (strcmp(addressbook->contact_details[i].Mobile_number, mob) == 0) //if the mobile number is valid,check it is unique or not
                    {
                        dup = 1;
                        break;
                    }
                }
                if (dup == 1)
                {
                    WARNING("Entered Mobile number already exists!\n");
                    WARNING("Mobile number must be unique.\n");
                }
                else
                {
                    strcpy(addressbook->contact_details[addressbook->contact_count].Mobile_number, mob); //if the mobile number is unique it storing to the structure
                    break;
                }
            }
        }
        while (1)
        {
            getchar();
            printf("Enter the Email id: ");
            scanf("%s", mail_id);  //add mail id
            if (valid_mail_id(mail_id))  //Checking the mail id is valid or not
            {
                int dup = 0;
                for (int i = 0; i < addressbook->contact_count; i++)
                {
                    if (strcmp(addressbook->contact_details[i].Mail_ID, mail_id) == 0)  //if the mail id is valid,check it is unique or not
                    {
                        dup = 1;
                        break;
                    }
                }
                if (dup == 1)
                {
                    WARNING("Entered Mail Id already exists!\n");
                    WARNING("Mail Id must be unique.\n");
                }
                else
                {
                    strcpy(addressbook->contact_details[addressbook->contact_count].Mail_ID, mail_id); //if the mail id is unique it storing to the structure
                    break;
                }
            }
        }
        // SUCCESS("CONTACT ADDED SUCCESSFULLY!\n");
        printf("╭──────────────────────────────────────────╮\n");
        printf("│                                          │\n");
        printf("│   \033[1;32mCONTACT ADDED SUCCESSFULLY\033[0m             │\n");
        printf("│                                          │\n");
        printf("╰──────────────────────────────────────────╯\n");

        addressbook->contact_count++;

        BLUE("Do you want to add another contact (Yes-1/No-0)");
        scanf("%d", &i);
    }

    return 0;
}
int list_contacts(AddressBook *addressbook)
{
    if (addressbook->contact_count > 0)
    {
        sort_contacts(addressbook);  //Sorting the contacts 

        printf("\n\t===============================================================\n");
        printf(" \t                      CONTACT LIST\n");
        printf("\t===============================================================\n");

        printf("+----------------------+----------------------+------------------------------+\n");
        printf("| %-20s | %-20s | %-28s |\n", "NAME", "MOBILE NUMBER", "EMAIL ID");
        printf("+----------------------+----------------------+------------------------------+\n");

        for (int i = 0; i < addressbook->contact_count; i++)
        {
            printf("| %-20s | %-20s | %-28s |\n", addressbook->contact_details[i].Name, addressbook->contact_details[i].Mobile_number, addressbook->contact_details[i].Mail_ID);

            printf("+----------------------+----------------------+------------------------------+\n");
        }

        printf("\t===============================================================\n");
    }
    else
    {
        WARNING("No Conatcts Found\n");
        return 0;
    }
}

int search_contacts(AddressBook *addressbook)
{
    int i = 1;
    while (i)
    {
        printf("Search Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4. Exit\nEnter the option : ");
        int choice;
        scanf("%d", &choice);  //Read the choice
        if (choice == 1)
        {
            name_search(addressbook);
        }
        if (choice == 2)
        {
            mobile_search(addressbook);
        }
        if (choice == 3)
        {

            mail_search(addressbook);
        }
        if (choice == 4)
        {
            return 0;
        }

        BLUE("Do you want to search again(Yes-1/No-0)");
        scanf("%d", &i);
    }
    return 0;
}
int update_contact(AddressBook *addressbook, int found)
{
    //Declaring the variables
    int opt;
    char name[20];
    char mob[11];
    char mail_id[32];
    BLUE("Which field do you want to edit\n");
    printf("1.Name\n2.Mobile Number\n3.Mail ID\n4.All details\n");
    scanf("%d", &opt);

    switch (opt)
    {
    case 1:
        while (1)
        {
            getchar();
            printf("Enter the name: ");
            scanf("%[^\n]", name);
            if (valid_name(name))   //Checking the name is valid or not
            {
                strcpy(addressbook->contact_details[found].Name, name);  //if the name is valid it stored into the structure
                // SUCCESS(":::EDIT SUCCESSFULLY:::\n");
                printf("╭──────────────────────────────────────────╮\n");
                printf("│                                          │\n");
                printf("│   \033[1;32mCONTACT EDITED SUCCESSFULLY\033[0m            │\n");
                printf("│                                          │\n");
                printf("╰──────────────────────────────────────────╯\n");
                printf("===============================================================\n");
                printf("+----------------------+----------------------+------------------------------+\n");
                printf("| %-20s | %-20s | %-28s |\n",
                       "NAME", "MOBILE NUMBER", "EMAIL ID");
                printf("+----------------------+----------------------+------------------------------+\n");

                printf("| %-20s | %-20s | %-28s |\n",
                       addressbook->contact_details[found].Name,
                       addressbook->contact_details[found].Mobile_number,
                       addressbook->contact_details[found].Mail_ID);

                printf("+----------------------+----------------------+------------------------------+\n");
                printf("===============================================================\n");
                break;
            }
        }
        break;

    case 2:
        while (1)
        {
            printf("Enter the mobile number: ");
            scanf("%s", mob);
            if (valid_mobile_number(mob))  //Checking the mobile number is valid or not
            {
                int dup = 0;
                for (int i = 0; i < addressbook->contact_count; i++)
                {
                    if (strcmp(addressbook->contact_details[i].Mobile_number, mob) == 0)  //if it is valid,checking it is unique or not
                    {
                        dup = 1;
                        break;
                    }
                }
                if (dup == 1)
                {
                    WARNING("Entered Mobile number already exists!\n");
                    WARNING("Mobile number must be unique.\n");
                }
                else
                {
                    strcpy(addressbook->contact_details[found].Mobile_number, mob); //if it is unique it store into the structure
                    // SUCCESS(":::EDIT SUCCESSFULLY:::\n");
                    printf("╭──────────────────────────────────────────╮\n");
                    printf("│                                          │\n");
                    printf("│   \033[1;32mCONTACT EDITED SUCCESSFULLY\033[0m            │\n");
                    printf("│                                          │\n");
                    printf("╰──────────────────────────────────────────╯\n");
                    printf("===============================================================\n");
                    printf("+----------------------+----------------------+------------------------------+\n");
                    printf("| %-20s | %-20s | %-28s |\n",
                           "NAME", "MOBILE NUMBER", "EMAIL ID");
                    printf("+----------------------+----------------------+------------------------------+\n");

                    printf("| %-20s | %-20s | %-28s |\n",
                           addressbook->contact_details[found].Name,
                           addressbook->contact_details[found].Mobile_number,
                           addressbook->contact_details[found].Mail_ID);

                    printf("+----------------------+----------------------+------------------------------+\n");
                    printf("===============================================================\n");
                    break;
                }
            }
        }

        break;

    case 3:
        while (1)
        {
            printf("Enter the Mail id: ");
            scanf("%s", mail_id);
            if (valid_mail_id(mail_id))   //Checking the mail id is valid or not
            {
                int dup = 0;
                for (int i = 0; i < addressbook->contact_count; i++)
                {
                    if (strcmp(addressbook->contact_details[i].Mail_ID, mail_id) == 0)   //Checking the mail id is unique or not
                    {
                        dup = 1;
                        break;
                    }
                }
                if (dup == 1)
                {
                    WARNING("Entered Mail ID already exists!\n");
                    WARNING("Mail ID must be unique.\n");
                }
                else
                {
                    strcpy(addressbook->contact_details[found].Mail_ID, mail_id);  //it is unique,store into the structure
                    // SUCCESS(":::EDIT SUCCESSFULLY:::\n");
                    printf("╭──────────────────────────────────────────╮\n");
                    printf("│                                          │\n");
                    printf("│   \033[1;32mCONTACT EDITED SUCCESSFULLY\033[0m            │\n");
                    printf("│                                          │\n");
                    printf("╰──────────────────────────────────────────╯\n");
                    printf("===============================================================\n");
                    printf("+----------------------+----------------------+------------------------------+\n");
                    printf("| %-20s | %-20s | %-28s |\n",
                           "NAME", "MOBILE NUMBER", "EMAIL ID");
                    printf("+----------------------+----------------------+------------------------------+\n");

                    printf("| %-20s | %-20s | %-28s |\n",
                           addressbook->contact_details[found].Name,
                           addressbook->contact_details[found].Mobile_number,
                           addressbook->contact_details[found].Mail_ID);

                    printf("+----------------------+----------------------+------------------------------+\n");
                    printf("===============================================================\n");
                    break;
                }
            }
        }
        break;

    case 4:
        while (1)
        {
            getchar();
            printf("Enter the name: ");
            scanf("%[^\n]", name);
            if (valid_name(name))
            {
                strcpy(addressbook->contact_details[found].Name, name);
                break;
            }
        }
        while (1)
        {
            printf("Enter the mobile number: ");
            scanf("%s", mob);
            if (valid_mobile_number(mob))
            {
                int dup = 0;
                for (int i = 0; i < addressbook->contact_count; i++)
                {
                    if (strcmp(addressbook->contact_details[i].Mobile_number, mob) == 0)
                    {
                        dup = 1;
                        break;
                    }
                }
                if (dup == 1)
                {
                    WARNING("Entered Mobile number already exists!\n");
                    WARNING("Mobile number must be unique.\n");
                }

                else
                {
                    strcpy(addressbook->contact_details[found].Mobile_number, mob);
                    break;
                }
            }
        }

        while (1)
        {
            printf("Enter the Mail id: ");
            scanf("%s", mail_id);
            if (valid_mail_id(mail_id))
            {
                int dup = 0;
                for (int i = 0; i < addressbook->contact_count; i++)
                {
                    if (strcmp(addressbook->contact_details[i].Mail_ID, mail_id) == 0)
                    {
                        dup = 1;
                        break;
                    }
                }
                if (dup == 1)
                {
                    WARNING("Entered Mail ID already exists!\n");
                    WARNING("Mail ID must be unique.\n");
                }
                else
                {
                    strcpy(addressbook->contact_details[found].Mail_ID, mail_id);
                    // SUCCESS(":::EDIT SUCCESSFULLY:::\n");
                    printf("╭──────────────────────────────────────────╮\n");
                    printf("│                                          │\n");
                    printf("│   \033[1;32mCONTACT EDITED SUCCESSFULLY\033[0m            │\n");
                    printf("│                                          │\n");
                    printf("╰──────────────────────────────────────────╯\n");
                    printf("===============================================================\n");
                    printf("+----------------------+----------------------+------------------------------+\n");
                    printf("| %-20s | %-20s | %-28s |\n",
                           "NAME", "MOBILE NUMBER", "EMAIL ID");
                    printf("+----------------------+----------------------+------------------------------+\n");

                    printf("| %-20s | %-20s | %-28s |\n",
                           addressbook->contact_details[found].Name,
                           addressbook->contact_details[found].Mobile_number,
                           addressbook->contact_details[found].Mail_ID);

                    printf("+----------------------+----------------------+------------------------------+\n");
                    printf("===============================================================\n");
                    break;
                }
            }
        }
        break;

    default:
        WARNING("Invalid Option\n");
        break;
    }
    return 0;
}
int edit_contact(AddressBook *addressbook)
{
    int i = 1;
    int choice, found;

    while (i)
    {
        printf("Edit Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            found = name_search(addressbook);
            if (found >= 0)
            {
                update_contact(addressbook, found);
            }
        }
        if (choice == 2)
        {
            found = mobile_search(addressbook);
            if (found >= 0)
            {
                update_contact(addressbook, found);
            }
        }
        if (choice == 3)
        {
            found = mail_search(addressbook);
            if (found >= 0)
            {
                update_contact(addressbook, found);
            }
        }
        if (choice == 4)
        {
            return 0;
        }
    }
    return 0;
}

int delete_contact(AddressBook *addressbook)
{
    //Declaring variables
    int choice, found = -1;
    int j = 1;
    while (j)
    {
        printf("Delete Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            found = name_search(addressbook);
            if (found != -1)
            {
                int i;
                BLUE("Do you want to delete this contact(Yes-1/No-0)");
                scanf("%d", &i);
                if (i == 1)  
                {
                    //Deleted the selected contacts
                    for (int i = 0; i < addressbook->contact_count; i++)
                    {
                        if (strcmp(addressbook->contact_details[i].Name,addressbook->contact_details[found].Name)==0)
                        {
                            for (int j = i; j < addressbook->contact_count; j++)
                            {
                                strcpy(addressbook->contact_details[j].Name, addressbook->contact_details[j + 1].Name);
                                strcpy(addressbook->contact_details[j].Mobile_number, addressbook->contact_details[j + 1].Mobile_number);
                                strcpy(addressbook->contact_details[j].Mail_ID, addressbook->contact_details[j + 1].Mail_ID);
                            }
                        }
                    }
                    addressbook->contact_count--;  //Decrement the contact count
                    // SUCCESS(":::CONTACT DELETED SUCCESSFULLY:::\n");
                    printf("╭──────────────────────────────────────────╮\n");
                    printf("│                                          │\n");
                    printf("│   \033[1;32mCONTACT DELETED SUCCESSFULLY\033[0m           │\n");
                    printf("│                                          │\n");
                    printf("╰──────────────────────────────────────────╯\n");
                }
            }
            break;
        case 2:
            found = mobile_search(addressbook);
            if (found != -1)
            {
                int i;
                BLUE("Do you want to delete this contact(Yes-1/No-0)");
                scanf("%d", &i);
                if (i == 1)
                {
                    for (int i = 0; i < addressbook->contact_count; i++)
                    {
                        if (strcmp(addressbook->contact_details[i].Mobile_number,addressbook->contact_details[found].Mobile_number)==0)
                        {
                            for (int j = i; j < addressbook->contact_count; j++)
                            {
                                strcpy(addressbook->contact_details[j].Name, addressbook->contact_details[j + 1].Name);
                                strcpy(addressbook->contact_details[j].Mobile_number, addressbook->contact_details[j + 1].Mobile_number);
                                strcpy(addressbook->contact_details[j].Mail_ID, addressbook->contact_details[j + 1].Mail_ID);
                            }
                        }
                    }
                    addressbook->contact_count--;
                    // SUCCESS(":::CONTACT DELETED SUCCESSFULLY:::\n");
                    printf("╭──────────────────────────────────────────╮\n");
                    printf("│                                          │\n");
                    printf("│   \033[1;32mCONTACT DELETED SUCCESSFULLY\033[0m           │\n");
                    printf("│                                          │\n");
                    printf("╰──────────────────────────────────────────╯\n");
                }
            }
            break;
        case 3:
            found = mail_search(addressbook);
            if (found != -1)
            {
                int i;
                BLUE("Do you want to delete this contact(Yes-1/No-0)");
                scanf("%d", &i);
                if (i == 1)
                {
                    for (int i = 0; i < addressbook->contact_count; i++)
                    {
                        if (strcmp(addressbook->contact_details[i].Mail_ID,addressbook->contact_details[found].Mail_ID)==0)
                        {
                            for (int j = i; j < addressbook->contact_count; j++)
                            {
                                strcpy(addressbook->contact_details[j].Name, addressbook->contact_details[j + 1].Name);
                                strcpy(addressbook->contact_details[j].Mobile_number, addressbook->contact_details[j + 1].Mobile_number);
                                strcpy(addressbook->contact_details[j].Mail_ID, addressbook->contact_details[j + 1].Mail_ID);
                            }
                        }
                    }
                    addressbook->contact_count--;
                    // SUCCESS(":::CONTACT DELETED SUCCESSFULLY:::\n");
                    printf("╭──────────────────────────────────────────╮\n");
                    printf("│                                          │\n");
                    printf("│   \033[1;32mCONTACT DELETED SUCCESSFULLY\033[0m           │\n");
                    printf("│                                          │\n");
                    printf("╰──────────────────────────────────────────╯\n");
                }
            }
            break;
        case 4:
            return 0;
        default:
            WARNING("Invalid input\n");
            break;
        }

        BLUE("Do you want to delete again(Yes-1/No-0)");
        scanf("%d", &j);
    }

    return 0;
}
int save_contacts(AddressBook *addressbook)
{
    FILE *fptr = fopen("contact.csv", "w");   //open the file in write mode
    if (fptr == NULL)   //checking the file is found or not
    {
        ERROR("File Not Found\n");
        return 0;
    }
    else
    {
        sort_contacts(addressbook);  //sorting the contacts before saving

        fprintf(fptr, "#%d\n", addressbook->contact_count);  //print the contact count into the file
        for (int i = 0; i < addressbook->contact_count; i++)
        {
            //printing the contact details
            fprintf(fptr, "%s,%s,%s\n", addressbook->contact_details[i].Name, addressbook->contact_details[i].Mobile_number, addressbook->contact_details[i].Mail_ID);
        }
    }
    // SUCCESS(":::CONTACTS SAVED SUCCESSFULLY:::\n");
    printf("╭──────────────────────────────────────────╮\n");
    printf("│                                          │\n");
    printf("│   \033[1;32mCONTACT SAVED SUCCESSFULLY\033[0m             │\n");
    printf("│                                          │\n");
    printf("╰──────────────────────────────────────────╯\n");

    fclose(fptr);   //Closing the file
}