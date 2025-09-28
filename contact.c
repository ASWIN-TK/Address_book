#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#define RED     "\x1b[31m"
#define RESET   "\x1b[0m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\x1b[34m"
int LOOK = 0;


int Name_condition(char *temp)  // checking the Necessory conditions for Valid Name
{
    if(temp[0] == ' ')
    {
        return 0;
    }


    while(*temp)
    {
        if( !isalpha(*temp) && *temp != '.' && *temp != ' ')  // checking if it is alphabet or not
        {
            return 0;
        }
        if(*temp == ' ' && *(temp+1) == ' ')
        {
            return 0;
        }
        temp++;
    }
    return 1;
}

int Phone_condition(char *temp, AddressBook *addressBook)  // checking the Necessory conditions for Valid Phone Number
{
    if(strlen(temp) != 10)  // checking if the Phone number has 10 digits.
    {
        printf(RED "\nInvalid !!\n10 Digits required\n" RESET);
        return 0;
    }


    if(temp[0] < '6')   // Checking if the phone number starts with 6 or greater than 6.
    {
        printf(RED "\nInvalid !!\nPhone number should not start with Digit less than 6\n" RESET);
        return 0;
    }

    for(int i = 0; i < addressBook->contactCount; i++)  // checking if the number is already present in the adressbook
    {
        if(strcmp(addressBook->contacts[i].phone, temp) == 0)
        {
           printf(RED "\nMobile Number already present!!!\n" RESET);
           return 0;
        }
    }

    while(*temp)   // checking if everything is a digit.
    {
        if(*temp < '0' || *temp > '9')
        {
            printf(RED "\nInvalid !!!\nOnly digits allowded\n" RESET);
            return 0;
        }
        temp++;
    }
    return 1;
}

int Email_condition(char *s, AddressBook *addressBook) //checking the necessory conditions for valid Email
{
    int len = strlen(s);
    if((s[len-1] != 'm') || (s[len - 2] != 'o') || (s[len - 3] != 'c') || (s[len - 4] != '.'))  //checking if .com is present
    {
        printf(RED "\nInvalid Email-id\n" RESET);
        return 0;
    }


    for(int i = 0; s[i] != '\0'; i++)  // checking whether the email has any blockletters.
    {
        if(isalpha(s[i]))
        {
            if(s[i] >= 'A'  && s[i] <= 'Z')
            {
                printf(RED "\nInvalid Email-id\n" RESET);
                return 0;
            }
        }
    }

    for(int i = 0; s[i] != '@'; i++)
    {
        if(!(isalnum(s[i])))
        {
            if(s[i] != '.')
            {
                printf(RED "\nInvalid Email-id\nAllowed Characters are 'a-z' '.' '0-9' \n" RESET);
                return 0;
            }
        }
    }

    for(int i = 0; i < addressBook->contactCount; i++)  // checking if the email is unique
    {
        if(strcmp(addressBook->contacts[i].email, s) == 0)
        {
            printf(RED "\nEmail ID Already Present !!!\n" RESET);
            return 0;
        }
    }

    char *temp = s;
    while(*temp != '@')
    {
        temp++;   
    }

    
    if(!(isalpha(s[0])))  // email should start with an alphabet
    {
        printf( RED "\nInvalid Email-id\n" RESET);
        return 0;
    }
    if(*(temp + 1) == '.')
    {
        printf(RED "\nInvalid Email-id\n" RESET);
        return 0;
    }
    temp++;
    while(*temp != '.')
    {
        if(!(isalpha(*temp)))
        {
            printf(RED "\nInvalid Email-id\n" RESET);
            return 0;
        }
        temp++;
    }

    if(temp[4] != '\0') // checking if the email ends with .com;
    {
        printf(RED "\nInvalid Email-id\n" RESET);
        return 0;
    }

    return 1;
}

void printBoxLine(int sn, int name, int phone, int email) // Table printing for Displaying the adressbook
{
    printf("╔");
    for (int i = 0; i < sn; ++i) printf("═");
    printf("╦");
    for (int i = 0; i < name; ++i) printf("═");
    printf("╦");
    for (int i = 0; i < phone; ++i) printf("═");
    printf("╦");
    for (int i = 0; i < email; ++i) printf("═");
    printf("╗\n");
}

void printBoxMid(int sn, int name, int phone, int email) // Table printing for Displaying the adressbook
{
    printf("╠");
    for (int i = 0; i < sn; ++i) printf("═");
    printf("╬");
    for (int i = 0; i < name; ++i) printf("═");
    printf("╬");
    for (int i = 0; i < phone; ++i) printf("═");
    printf("╬");
    for (int i = 0; i < email; ++i) printf("═");
    printf("╣\n");
}

void printBoxBottom(int sn, int name, int phone, int email) // Table printing for Displaying the adressbook
{
    printf("╚");
    for (int i = 0; i < sn; ++i) printf("═");
    printf("╩");
    for (int i = 0; i < name; ++i) printf("═");
    printf("╩");
    for (int i = 0; i < phone; ++i) printf("═");
    printf("╩");
    for (int i = 0; i < email; ++i) printf("═");
    printf("╝\n");
}

int highlight(char *s1, char *s2)
{
    char *l = s1;
    while(*s1)
    {
        int len = strlen(s2);

        char *t = strcasestr(s1, s2);
        if(t == NULL)
        {
            break;
        }
        else
        {
            while(s1 != t)
            {
                printf("%c", *s1);
                s1++;
            }
            while(len)
            {
                printf(YELLOW "%c" RESET, *s1);
                s1++;
                len--;
            }

        }
    }

    while(*s1)
    {
        printf("%c", *s1);
        s1++;
    }
    return strlen(l);
}

void printName(AddressBook *addressBook, char *s)
{
    int sn_len = 6, name_len = 20, phone_len = 14, email_len = 30;
    char ch = ' ';

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("║ %-*d ║ ", sn_len-2, i+1);  

        putchar(ch);                         
        int vis_count = 1;                   

        vis_count += highlight(addressBook->contacts[i].name, s);  

        int padding = (name_len-2) - vis_count;
        for (int j = 0; j < padding; ++j) putchar(' ');            

        printf(" ║ %-*s ║ %-*s ║\n",phone_len-2, addressBook->contacts[i].phone,
        email_len-2, addressBook->contacts[i].email);

    }

}

void printPhone(AddressBook *addressBook, char *s)
{
    int sn_len = 6, name_len = 20, phone_len = 14, email_len = 30;
    char ch = ' ';

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("║ %-*d ║ %-*s ║ ", sn_len-2, i+1,name_len-2, addressBook->contacts[i].name);  

        putchar(ch);                         
        int vis_count = 1;                   

        vis_count += highlight(addressBook->contacts[i].phone, s);  

        int padding = (phone_len-2) - vis_count;
        for (int j = 0; j < padding; ++j) putchar(' ');            

        printf(" ║ %-*s ║\n",
        email_len-2, addressBook->contacts[i].email);

    }
}

void printEmail(AddressBook *addressBook, char *s)
{
    int sn_len = 6, name_len = 20, phone_len = 14, email_len = 30;
    char ch = ' ';

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("║ %-*d ║ %-*s ║ %-*s ║", sn_len-2, i+1,name_len-2, addressBook->contacts[i].name, phone_len-2, addressBook->contacts[i].phone);  

        putchar(ch);                         
        int vis_count = 1;                   

        vis_count += highlight(addressBook->contacts[i].email, s);  

        int padding = (email_len-2) - vis_count;
        for (int j = 0; j < padding; ++j) putchar(' ');            

        printf("  ║\n");

    }
}

void print(AddressBook *addressBook) // Printing the adressbook
{    
    int sn_len = 6, name_len = 20, phone_len = 14, email_len = 30;

    printBoxLine(sn_len, name_len, phone_len, email_len);
    printf( "║ %-*s ║ %-*s ║ %-*s ║ %-*s ║\n", sn_len-2, "SlNo", name_len-2, "Name",
         phone_len-2, "Phone", email_len-2, "Email");
    printBoxMid(sn_len, name_len, phone_len, email_len);


    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("║ %-*d ║ %-*s ║ %-*s ║ %-*s ║\n", sn_len-2, i+1, name_len-2, addressBook->contacts[i].name, phone_len-2, 
            addressBook->contacts[i].phone, email_len-2, addressBook->contacts[i].email);
    }

    printBoxBottom(sn_len, name_len, phone_len, email_len);

}

void printCase(AddressBook *addressBook, char *cond, char *s) // Printing the adressbook
{    
    int sn_len = 6, name_len = 20, phone_len = 14, email_len = 30;

    printBoxLine(sn_len, name_len, phone_len, email_len);
    printf( "║ %-*s ║ %-*s ║ %-*s ║ %-*s ║\n", sn_len-2, "SlNo", name_len-2, "Name",
         phone_len-2, "Phone", email_len-2, "Email");
    printBoxMid(sn_len, name_len, phone_len, email_len);

    if(!(strcasecmp(cond, "Name")))
    {
        printName(addressBook, s);
    }
    if(!(strcasecmp(cond, "Phone")))
    {
        printPhone(addressBook, s);
    }
    if(!(strcasecmp(cond, "Email")))
    {
        printEmail(addressBook, s);
    }

    printBoxBottom(sn_len, name_len, phone_len, email_len);

}

void listContacts(AddressBook *addressBook, int sortCriteria)  // Function to list all the entries in the adressbook
{
    int n = addressBook->contactCount;
    if(!n)
    {
        printf(RED "\nNO Contacts!!!\n" RESET);
        return;
    }
    switch(sortCriteria)
    {
        case 1:
        for(int i = 0; i < n - 1; i++) // sorting based on name
        {
            for(int j = 0; j < n - i -1; j++)
            {
                int compare = strcasecmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name);
                if(compare > 0)
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                }
                
            }
        }
        print(addressBook);  // print the adressbook.
        break;

        case 2:
        for(int i = 0; i < n - 1; i++) // sorting based on phone number
        {
            for(int j = 0; j < n - i -1; j++)
            {
                int compare = strcasecmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone);
                if(compare > 0) 
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                }
            }
        }
        print(addressBook); // print the adressbook
        break;


        case 3:
        for(int i = 0; i < n - 1; i++) //sort based on email.
        {
            for(int j = 0; j < n - i -1; j++)
            {
                int compare = strcasecmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email);
                if(compare > 0)
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                }
                
            }
            print(addressBook);// print the adressbook
            break;
        }

        
        default:
        printf(RED "Wrong selection\n" RESET);
    }
    
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    FILE *fp = fopen("contacts.txt", "r");
    char ch;
    while((ch = getc(fp) != EOF))
    {
        fseek(fp, -1, SEEK_CUR);
        
        fscanf(fp, "%[^,],%[^,],%s\n", addressBook->contacts[addressBook->contactCount].name, addressBook->contacts[addressBook->contactCount].phone, 
        addressBook->contacts[addressBook->contactCount].email);
        addressBook->contactCount++;
    }

    fclose(fp);
    
    
}

void Exit(AddressBook *addressBook) {
    if(LOOK)
    {
        printf(RED "\nAre You Sure You Want To Exit Without Saving\n" RESET);
        printf("1. Exit\n2. Save And Exit\n3. Discard\n\nEnter your choise: ");
        int choice;
        scanf("%d", &choice);
        do
        {
            switch (choice)
            {
            case 1:
                printf("Exiting...\n");
                exit(EXIT_SUCCESS);
                break;
            case 2:
                saveContactsToFile(addressBook);
                printf("Exiting...\n");
                exit(EXIT_SUCCESS);
                break;
            case 3:
                return;
                break;
            default:
                
                break;
            }

        } while (choice != 1 && choice != 2);
        
    }
    else
    {
        printf("Exiting...\n");
        exit(EXIT_SUCCESS); 
    }
}

void createContact(AddressBook *addressBook)  // Function used to create a new contact
{
	/* Define the logic to create a Contacts */
    if(addressBook->contactCount > 100)  // checking if the adressbook is full
    {
        printf(RED "\nContact is Full!!!\n" RESET);
        return;
    }
    char temp[50];
    int res = 0;
    do
    {
        getchar();
        printf("\nEnter your Name: "); 
        
        scanf("%[^\n]", temp);  // Entering the name.
        res = Name_condition(temp); // Validating the name.
        if(!res)
        {
            printf(RED "\nInvalid Name\nPlease re-enter the Name\n" RESET);
        }
    }while(res != 1);
    
    strcpy(addressBook -> contacts[addressBook->contactCount].name, temp);  // adding the name to adressbook

    res = 0;
    do
    {
        getchar();
        printf("\nEnter your Mobile number:");
        
        scanf("%[^\n]", temp);  // entereing the Phone number
        res = Phone_condition(temp, addressBook); // validating the Phone Number
        if(!res)
        {
            printf("\nPlease re-enter the Number\n");
        }
    }while(res != 1);

    strcpy(addressBook -> contacts[addressBook->contactCount].phone, temp);  // adding the phone number in the adressbook

    res = 0;
    do
    {
        getchar();
        printf("\nEnter your email id: ");
        
        scanf("%[^\n]", temp);   // entering the email
        res = Email_condition(temp, addressBook); // validating the email
        if(!res)
        {
            printf("\nPlease re-enter the email id\n");
        }
    } while (res != 1);

    strcpy(addressBook -> contacts[addressBook->contactCount].email, temp);  // adding the email to addressbook 

    printf(GREEN "\nContact added Successfully !!!\n" RESET);
    LOOK = 1;
    addressBook->contactCount++;  // increasing the number of contact in adressbook
}
 
int my_strcmp(char *s1, char *s2)  // compare given 2 strings without considering the Case.
{
    if(strcasestr(s1,s2) == NULL)
    {
        return 0;
    }
    else
    {
        return 1;
    }
}

int my_isdigit(char *s)
{
    while(*s)
    {
        if(!(*s >= '0' && *s <= '9'))
        {
            return 0;
        }
        s++;
    }
    return 1;
}

int search(AddressBook *addressBook, AddressBook *temp)  
{
    printf("1. Search By Name\n2. Search By Phone\n3. Search By email\n");
    printf("Enter your choice: ");

    
    int choice;
    char str[20];
    int res;
    int flag = 0;
    int count = 0;
    scanf("%d", &choice);   // Taking user input to determine the searching criteria.
    switch(choice)
    {
        case 1:    // search by name
        do
        {
        printf("\nEnter the Name: ");
        getchar();
        scanf("%[^\n]", str);
        res = Name_condition(str);
    
        if(!res)
        {
            printf(RED "Invalid Name Format\n" RESET);
        }
        } while (res != 1);
        

        flag = 0;
        for(int i = 0; i < addressBook->contactCount; i++)   
        {
            res = my_strcmp(addressBook->contacts[i].name, str);  // checking for matching substing given in the main string
            if(res)
            {
                flag  = 1;
                temp->contacts[count] = addressBook->contacts[i];
                count++;
            }
        }
        temp->contactCount = count;
        if(!flag)   // if no string matches
        {
            printf(RED "\nNo Contacts Found!!!\n" RESET);
            return 0;
        }
        else
        {
            printCase(temp, "Name", str);  // printing all the available contacts
        }
        if (count <= 1)
        {
            return count;
        }
        
        
        break;



        case 2:  // Search by Phone number.
        do
        {
        printf("\nEnter the Phone Number: ");
        getchar();
        scanf("%[^\n]", str);
        res = my_isdigit(str);
        if(!res)
        {
            printf(RED "Invalid Phone Number Format!!\n" RESET);
        }
        } while (res != 1);
        
        flag = 0;
        for(int i = 0; i < addressBook->contactCount; i++)  
        {
            res = my_strcmp(addressBook->contacts[i].phone, str);  // checking for matching substing given in the main string
            if(res)
            {
                flag  = 1;
                temp->contacts[count] = addressBook->contacts[i];
                count++;
            }
        }
        temp->contactCount = count;
        if(!flag)   // if no string matches
        {
            printf(RED "\nNo Contacts Found!!!\n" RESET);
        }
        else
        {
            printCase(temp, "Phone", str);    // printing all the available contacts
        }
        return count;
        break;


        case 3:   // search by email.
        printf("\nEnter the email id: ");
        getchar();
        scanf("%[^\n]", str);
        flag = 0;
        for(int i = 0; i < addressBook->contactCount; i++)
        {
            res = my_strcmp(addressBook->contacts[i].email, str);  // checking for matching substing given in the main string
            if(res)
            {
                flag  = 1;
                temp->contacts[count] = addressBook->contacts[i];
                count++;
            }
        }
        temp->contactCount = count;
        if(!flag)// if no string matches
        {
            printf(RED "\nNo Contacts Found!!!\n" RESET);
        }
        else{
            printCase(temp, "Email", str);// printing all the available contacts
        }
        return count;
        break;


        default:  // If no entries matched
        printf(RED "\nWrong Entry!!!\n" RESET);
    }
    
}

void searchContact(AddressBook *addressBook)   // Function defined to search a contact
{
    AddressBook temp;
    int count = search(addressBook,&temp);
}

int conformation(char *s1, char*s2, char *s3)   // Function to ask users conformation before any changes.
{
    printf(  RED "\nAre you sure you want to edit %s '%s' to '%s'\n"   RESET, s1, s2, s3);
    char ch;

   do
   {
         printf("Enter (Y/N) :");
        getchar();
        scanf("%c", &ch);
    
        if(ch == 'Y' || ch == 'y')
        {
        return 1;
        }
        else if(ch == 'N'|| ch == 'n')
        {
        return 0;
        }
        else{
        printf(RED "Recieved Invalid Input" RESET);
        }
   }while(1);
}

void my_edit(AddressBook *addressBook, int i)
{
    printf( GREEN "Contact Found\n" RESET);
    printf("\nSelect the field you want to edit\n");  
    printf("\n1. Name\n2. Phone Number\n3. email\n\nEnter your choice: ");
    int choice;
    scanf("%d", &choice);  // Asking for users choice to edit the field
    int res;
    char str[20];
    switch (choice)
    {
    case 1:  // edit name
    do
    {
        printf("Enter the New Name: " );

        getchar();
        scanf("%[^\n]", str);
        res = Name_condition(str);  // Validating the new name
        if(!res)
        {
            printf( RED "Invalid Name!!!\n\n" RESET);
            printf("Please re-");    
        }
    }while(res != 1);
    if(conformation("Name", addressBook->contacts[i].name, str))  // Asking for users conformation to edit
    {
        strcpy(addressBook->contacts[i].name, str);
        LOOK = 1;
        printf(GREEN"\nContact Edited Succesfully\n"RESET);
    }
    
    break;
                    

    case 2: // Edit Phone number
    do
    {
        printf("Enter the New Number: ");

        getchar();
        scanf("%[^\n]", str);
        res = Phone_condition(str, addressBook); // Validating the New Phone Number
        if(!res)
        {
            printf( RED "Invalid Phone Number!!!\n\n" RESET);
            printf("Please re-"); 
        }
    }while(res != 1);
    if(conformation("Phone Number", addressBook->contacts[i].phone, str)) // Asking for users conformation to edit
    {
        strcpy(addressBook->contacts[i].phone, str);
        LOOK = 1;
        printf(GREEN "Contact Edited Succesfully\n" RESET);
    }
    break;
                

    case 3:  // Edit the email id
    do
    {
        printf("Enter the New Email_Id: ");

        getchar();
        scanf("%[^\n]", str);
        res = Email_condition(str, addressBook); /// Validatong the new Email-id
        if(!res)
            {
                 printf( RED "Invalid Email!!!\n\n" RESET);
                printf("Please re-"); 
            }
    }while(res != 1);
                    
    if(conformation("Email", addressBook->contacts[i].email, str))// Asking for users conformation to edit
    {
        strcpy(addressBook->contacts[i].email, str);
        LOOK = 1;
        printf(GREEN "Contact Edited Succesfully\n" RESET);
    }
    break; 
                    
                    
    default: // for any Wrong entry
        printf(RED "\nWrong Entry\n" RESET);
        break;
    }
                
}

void editContact(AddressBook *addressBook)
{
	AddressBook temp;
    int count = search(addressBook, &temp);  // Collects the number of matching contacts from the search.
    if(count == 0)
    {
        return;
    }
    else if(count == 1)  
    {
        for(int i = 0; i < addressBook->contactCount; i++)
        {
            if(strcmp(addressBook->contacts[i].phone, temp.contacts[count-1].phone) == 0)
            {
                my_edit(addressBook, i);  // call the edit function
            }
        }
    }
    else  // if more than one contact matched
    {
        int choice;
        do
        {
        printf("Select the contact You want to Edit: ");
        scanf("%d", &choice);
        if(choice > count)
        {
            printf(RED "Enter valid choice\n" RESET);
        }
        } while (choice > count);

        for(int i = 0; i < addressBook->contactCount; i++) // finding the matching contact with respect to users choice
        {
            if(strcmp(addressBook->contacts[i].phone, temp.contacts[choice-1].phone) == 0)
            {
                my_edit(addressBook, i); //  calling edit function
            }
        }
        
    }
}

void delete(AddressBook *addressBook, int n, AddressBook *temp)  // function to delete a required contact.
{
    for(int i = 0; i < addressBook->contactCount; i++)   // finding the matched contact
        {
            if(strcmp(addressBook->contacts[i].phone, temp->contacts[n-1].phone) == 0)
            {
                char ch;
                printf(RED "Are You Sure You Want to Delete Contact '%s'(Y/N) :"  RESET, addressBook->contacts[i].name);
                getchar();
                scanf("%c", &ch);
                if(ch == 'Y' || ch == 'y')  // Asking for conformation
                {
                    for(int j = i; j < addressBook->contactCount-1; j++)  // removing the selected contact
                    {
                        addressBook->contacts[j] = addressBook->contacts[j+1];
                    }
                    addressBook->contactCount--;  // reducing the adressbook count.
                    LOOK = 1;
                    printf(GREEN "\nContact Deleted Successfully !!!\n" RESET);
                }
                else
                {
                    return;
                }
            }
        }
    
}

void deleteContact(AddressBook *addressBook)
{
    AddressBook temp;
	int count = search(addressBook, &temp);  // Collects the number of matching contacts from the search.
    if(count == 0)
    {
        return;
    }
    else if (count == 1)
    {
        delete(addressBook, count, &temp);
    }
    else  // If more than one contact matched
    {
        int choice;
        do
        {
            printf("\nSelect the contact You want to delete: ");
            scanf("%d", &choice);
            if(choice > count)
            {
                printf(RED "Enter valid choice\n" RESET);
            }

        } while (choice > count);

        delete(addressBook, choice, &temp);  // delete the matched contact.
        
    }
}

void saveContactsToFile(AddressBook *addressBook) {
    FILE *fp = fopen("contacts.txt", "w");
    LOOK = 0;
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
    fclose(fp);

    printf(GREEN "\nContacts Saved Successfully\n" RESET);
  
}