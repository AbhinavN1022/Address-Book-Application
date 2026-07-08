#include <stdio.h>
#include "contact.h"
#include <string.h>
#include<ctype.h>

void lowercase(char str[])
{
    for(int i=0 ; str[i]!='\0' ; i++)
    {
        str[i]=tolower(str[i]);   //convert the uppercase letters into lowercase letters
    }
}
void sort_contacts(AddressBook *addressbook)
{
    char temp[30],str1[30],str2[30];
    for(int i=0 ; i<addressbook->contact_count-1 ; i++)
    {
        for(int j=0 ; j<addressbook->contact_count-i-1 ; j++)
        {
            strcpy(str1,addressbook->contact_details[j].Name);   //copy the name
            strcpy(str2,addressbook->contact_details[j+1].Name);  //copy the name
            lowercase(str1); //convert to lowercase
            lowercase(str2); //convert to lowercase
            if(strcmp(str1,str2)>0)  //comparing both names
            {
                //shifting
                strcpy(temp,addressbook->contact_details[j].Name);
                strcpy(addressbook->contact_details[j].Name,addressbook->contact_details[j+1].Name);
                strcpy(addressbook->contact_details[j+1].Name,temp);

                strcpy(temp,addressbook->contact_details[j].Mobile_number);
                strcpy(addressbook->contact_details[j].Mobile_number,addressbook->contact_details[j+1].Mobile_number);
                strcpy(addressbook->contact_details[j+1].Mobile_number,temp);

                strcpy(temp,addressbook->contact_details[j].Mail_ID);
                strcpy(addressbook->contact_details[j].Mail_ID,addressbook->contact_details[j+1].Mail_ID);
                strcpy(addressbook->contact_details[j+1].Mail_ID,temp);
            }
        }
    }
}