#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
void listContacts(AddressBook *addressBook) 
{
    // Sort contacts based on the chosen criteria
    //bubble sort.

    printf("\n-----------------------------------------------------------------\n");
    printf("                         CONTACT LIST                              \n");
    printf("-----------------------------------------------------------------\n");
    int i,j;
    Contact temp;
    for(i=0; i<addressBook->contactCount-1; i++)
    {
        for(j=0; j<addressBook->contactCount-1-i; j++)
        {
            if(strcasecmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name)>0)
            {
                temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j+1];
                addressBook->contacts[j+1] = temp;
            }
        }
    }
    printf("%-6s %-18s %-13s %s\n","Sl.No","Name","Phone","Email");
    for(i=0; i < addressBook->contactCount; i++)
    {
        printf("%-6d %-18s %-13s %s\n", i+1, addressBook->contacts[i].name,
                                        addressBook->contacts[i].phone,
                                        addressBook->contacts[i].email);
    }
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

int validate_name(char *str)
{
    int i;
    for(i=0; str[i]; i++)
    {
        if(!(isalpha(str[i])|| (str[i]==' ') || (str[i]=='.')))
        {
            return 0;
        }
    }
    return 1;
}

int validate_phone(char *str)
{
    int i;
    if(strlen(str)!=10)
    {
        return 0;
    }
    for(i=0; str[i]; i++)
    {
        if(!(isdigit(str[i])))
        {
            return 0;
        }
    }
    return 1;
}

int validate_mail(char *str)
{
    int i;
    int at=-1, dot=-1;
    if(!islower(str[0]))
    {
        return 0;
    }
    for(i=0; str[i]; i++)
    {
        if(!(islower(str[i]) || isdigit(str[i]) || str[i]=='@' || str[i]=='.'))
        {
            return 0;
        }
        if(str[i]=='@')
        {
            if(at != -1)
            {
                return 0;
            }
            at=i;
        }

        if(str[i]=='.')
        {
            if(dot != -1)
            {
                return 0;
            }
            dot=i;
        }

    }
    if(at==-1|| dot==-1||at>dot || dot==at+1)
    {
        return 0;
    }
    for(i=at+1; i<dot; i++)
    {
        if(!(str[i]>='a' && str[i]<='z'))
            return 0;
    }
    if(!(str[dot+1]=='c' && str[dot+2]=='o' && str[dot+3]=='m'&&str[dot+4]=='\0'))
    {
        return 0;
    }
    return 1;
}

void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    if(addressBook->contactCount >= MAX_CONTACTS)
    {
        printf(RED "Address Book is full\n" RESET);
        return;
    }

    char str1[50];
    char str2[11];
    char str3[20];

    int i, res;
    int found;
    do{
        printf("Enter name : ");
        scanf(" %[^\n]", str1);
        res = validate_name(str1);
    }while(res == 0);
    strcpy(addressBook->contacts[addressBook->contactCount].name, str1);

    do
    {
        printf("Enter phone: ");
        scanf("%s",str2);
        res=validate_phone(str2);
        if(res)
        {
            found = 0;
            for(i=0; i<addressBook->contactCount; i++)
            {
                if(strcmp(str2, addressBook->contacts[i].phone) == 0)
                {
                    found = 1;
                    break;
                }
            }

            if(found)
            {
                printf(RED "Phone number already exists. Enter another number.\n" RESET);
                res = 0;
            }
        }
    } while(res == 0);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, str2);

    do{
        printf("Enter the email : ");
        scanf("%s", str3);
        res = validate_mail(str3);
        if(res)
        {
            found=0;
            for(i=0; i<addressBook->contactCount; i++)
            {
                if(strcmp(str3, addressBook->contacts[i].email)==0)
                {
                    found=1;
                    break;
                }
            }
            if(found)
            {
                printf(RED "email number already exists. Enter another email.\n" RESET);
                res = 0;
            }
        }
    }while(res==0);
    strcpy(addressBook->contacts[addressBook->contactCount].email, str3);
    
    addressBook->contactCount++;
    printf(GREEN "Contact added successfully!!\n" RESET);
}

int searchContact(AddressBook *addressBook)
{
    int choice;
    int i;
    int sl_No;
    int count = 0;
    int match[100];
    char search[50];

    printf(MAGENTA "\nChoice to search by\n" RESET);
    printf("1.Name\n");
    printf("2.phone\n");
    printf("3.email\n");
    printf(BLUE "Enter choice: " RESET);
    scanf("%d", &choice);

    printf(BLUE "Enter search value: " RESET);
    scanf(" %[^\n]", search);

    for(i = 0; i < addressBook->contactCount; i++)
    {
        if(choice == 1)
        {
            if(strcasestr(addressBook->contacts[i].name, search) != NULL)
            {
                count++;
                match[count-1] = i;
            }
        }
        else if(choice == 2)
        {
            if(strcasestr(addressBook->contacts[i].phone, search) != NULL)
            {
                count++;
                match[count-1] = i;
            }
        }
        else if(choice == 3)
        {
            if(strcasestr(addressBook->contacts[i].email, search) != NULL)
            {
                count++;
                match[count-1] = i;
            }
        }
        else
        {
            printf(MAGENTA "Invalid choice\n" RESET);
            return -1;
        }
    }

    if(count == 0)
    {
        printf(YELLOW "Contact Not Found\n" RESET);
        return -1;
    }

    printf("\n%-6s %-18s %-13s %s\n",
           "Sl.No", "Name", "Phone", "Email");

    for(i = 0; i < count; i++)
    {
        printf("%-6d %-18s %-13s %s\n",
               i + 1,
               addressBook->contacts[match[i]].name,
               addressBook->contacts[match[i]].phone,
               addressBook->contacts[match[i]].email);
    }

    if(count == 1)
    {
        return match[0];
    }

    printf(BLUE "Enter sl.No: " RESET);
    scanf("%d", &sl_No);

    if(sl_No < 1 || sl_No > count)
    {
        printf(MAGENTA "Invalid sl.No\n" RESET);
        return -1;
    }

    return match[sl_No - 1];
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    int index;
    int choice;
    int i;
    int found;
    char str[50];
    int res;

    index = searchContact(addressBook);

    if(index==-1)
    {
        printf(YELLOW "Contact Not Found\n" RESET);
        return;
    }
    printf(MAGENTA "\nWhat do you want to edit?\n" RESET);
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if(choice==1)
    {
        do
        {
            printf(CYAN "Enter new name: " RESET);
            scanf(" %[^\n]",str);
            res=validate_name(str);
        } while (res==0);
        strcpy(addressBook->contacts[index].name,str);
    }

    else if(choice==2)
{
    do
    {
        printf(CYAN "Enter new phone: " RESET);
        scanf("%s",str);

        res=validate_phone(str);

        if(res)
        {
            found=0;

            for(i=0; i<addressBook->contactCount; i++)
            {
                if(i!=index && strcmp(str, addressBook->contacts[i].phone)==0)
                {
                    found=1;
                    break;
                }
            }

            if(found)
            {
                printf(RED "Phone number already exists. Enter another number.\n" RESET);
                res=0;
            }
        }

    } while(res==0);
    strcpy(addressBook->contacts[index].phone,str);
}

else if(choice==3)
{
    do
    {
        printf(CYAN "Enter new mail: " RESET);
        scanf("%s",str);

        res=validate_mail(str);

        if(res)
        {
            found=0;

            for(i=0; i<addressBook->contactCount; i++)
            {
                if(i!=index && strcmp(str, addressBook->contacts[i].email)==0)
                {
                    found=1;
                    break;
                }
            }

            if(found)
            {
                printf(RED "This email already exists. Enter another email id.\n" RESET);
                res=0;
            }
        }

    } while(res==0);
    strcpy(addressBook->contacts[index].email,str);
}

    else{
        printf(YELLOW "Invalid Choice\n" RESET);
        return;
    }

    printf(GREEN "Contact edited Successfully!!\n" RESET); 
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    int index;
    int i;

    index = searchContact(addressBook);
    if(index==-1)
    {
        printf(YELLOW "Contact Not Found\n" RESET);
        return;
    }

    for(i=index; i<addressBook->contactCount-1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i+1];
    }

    addressBook->contactCount--;
    printf(GREEN "Contact deleted successfully!!\n" RESET);
}
