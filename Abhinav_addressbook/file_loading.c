#include<stdio.h>
#include "contact.h"
int file_loading(AddressBook *addressbook) 
{
    FILE* fptr=fopen("contact.csv","r");   //Opening the file in read mode.
    if(fptr==NULL)  //Checking the file is found or not.
    {
        ERROR("File Not Found\n");
        return 0;
    }
    else
    {
        fscanf(fptr,"#%d\n",&addressbook->contact_count);  //Reading the contact count in the file
        for(int i=0 ; i<addressbook->contact_count ; i++)
        {
            //Reading the contact details.
            fscanf(fptr,"%[^,],%[^,],%[^\n]\n",addressbook->contact_details[i].Name,addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i].Mail_ID);
        }
    }
    fclose(fptr); //close the file
}