#include "addressbook.h"


// Function to check for duplicate phone numbers
int duplicatephn(struct AddressBook *addressBook,char temp[]){
    int c=0;
    for(int i=0;i<(*addressBook).contactCount;i++){
        // Comparing the input phone number with existing phone numbers in the address book
        if(strcmp(temp,(*addressBook).contacts[i].phone)==0){
            c++;
        }
    }
    return c;
}

// Function to check for duplicate email addresses
int duplicatemail(struct AddressBook *addressBook,char temp[]){
    int c=0;
    for(int i=0;i<(*addressBook).contactCount;i++){
        // Comparing the input email with existing emails in the address book
        if(strcmp(temp,(*addressBook).contacts[i].email)==0){
            c++;
        }
    }
    return c;
}

// Function to validate phone number
int validatephn(char phn[]){
int flag=0;
//checking length of phn no.
if(strlen(phn)!=10){
    flag=1;
}
//checking first digit of phn no.
else if(phn[0]!='6' && phn[0]!='7' && phn[0]!='8' && phn[0]!='9'){
    flag=1;
}
//checking if phn no. contains only digits
else{
   for(int i=0;phn[i]!='\0';i++){
    if(!isdigit(phn[i])){
        flag=1;
        break;
    }
   }
}
return flag;
}

// Function to validate email address
int validatemail(char mail[]){
int flag1=0;
//checking if first character is an alphabet
if(!isalpha(mail[0])){
    flag1=1;
}
//checking if email ends with ".com"
else if(mail[strlen(mail)-4]!='.'&& mail[strlen(mail)-3]!='c' && mail[strlen(mail)-2]!='o' && mail[strlen(mail)-1]!='m'){
        flag1=1;
}
//checking if email contains '@' character
else if(strchr(mail,'@')==NULL){
    flag1=1;
}
//converting uppercase letters to lowercase
else{
    for(int i=0;mail[i]!='\0';i++){
        if(mail[i]>='A'&& mail[i]<='Z'){
            mail[i]=mail[i]+32;
        }
    }
}
return flag1;
}

// Function to add a new contact
void add_contact(struct AddressBook *addressBook)
{
printf("NAME:");
scanf("%s",(*addressBook).contacts[(*addressBook).contactCount].name);
char phn[20];
int f=0;
while(1){
  printf("PHONE NO.:");
  scanf("%s",phn);
  int flag=validatephn(phn);
  int t=duplicatephn(addressBook,phn);
  //checking if phn no. is valid and not duplicate if yes copying phn no. to contact list 
  if(flag==0&&t==0){
        strcpy((*addressBook).contacts[(*addressBook).contactCount].phone,phn);
        f++;
        break;
  }
  else
    printf("Invalid phone number\n");
  }
while(1){
   char mail[20];
   printf("EMAIL:");
   scanf("%s",mail);
   int flag=validatemail(mail);
   int t=duplicatemail(addressBook,mail);
   //checking if email is valid and not duplicate if yes copying email to contact list
   if(flag==0&&t==0){
      strcpy((*addressBook).contacts[(*addressBook).contactCount].email,mail);
      f++;
      break;
   }
   else
      printf("Invalid email\n");
   }
   //if both phn no. and email are valid and not duplicate incrementing contact count
   if(f==2){
      (*addressBook).contactCount++;
   }
}

// Function to search for a contact
void search_contact(struct AddressBook *addressBook)
{ 
    // Resetting the index record size before searching
    (*addressBook).ir_size=0;
    // Checking if there are any contacts to search
    if((*addressBook).contactCount==0){
        printf("No contacts found\n");
        return;
    }
    // Displaying the search menu and getting the user's choice
    int choice;
    printf("\nDisplay Menu:\n");
	printf("1. Search by name\n");
	printf("2. Search by no.\n");
	printf("3. Search by emailid\n");
	printf("Enter your choice: ");
    scanf("%d", &choice);
    switch (choice) 
	{
	    case 1:{
           // Searching by name
           char name[20];
           printf("enter name:");
		   scanf("%s",name);
           int x=(*addressBook).contactCount;
           int i=0,temp,f=0;
           printf("%-4s %-15s%-13s %-30s\n","SNo.","Name","PhnNo.","EmailId");
           int n=0;
           // Looping through the contacts to find matches by name
           while(x!=0){
              temp=strcmp(name,(*addressBook).contacts[i].name);
              // If a match is found, display the contact and update the index record
              if(temp==0){
                printf("%-4d %-15s%-13s %-30s\n",n+1,(*addressBook).contacts[i].name,(*addressBook).contacts[i].phone,(*addressBook).contacts[i].email);
                (*addressBook).index_record[n]=i;
                (*addressBook).ir_size++;// Incrementing the size of the index record
                n++;// Incrementing the count of matching contacts
                f=1;// Setting the flag to indicate that a match was found
             }
            i++;// Incrementing the index to check the next contact
            x--;// Decrementing the count of remaining contacts to check
            }
            // If no matches were found, display a message indicating that the contact was not found
            if(f==0){
              printf("contact not found");
            }
		break;
        }
	    case 2:{
            // Searching by phone number
            char contact[10];
            printf("enter phn no.");
            scanf("%s",contact);
            int flag=validatephn(contact);
            // If the phone number is valid, search for matching contacts
            if(flag==0){
               int y=(*addressBook).contactCount;
               int j=0,temp1,f1=0;
               printf("%-4s %-15s%-13s %-30s\n","SNo.","Name","PhnNo.","EmailId");
               int n1=0;
               // Looping through the contacts to find matches by phone number
               while(y!=0){
                 temp1=strcmp(contact,(*addressBook).contacts[j].phone); 
                 // If a match is found, display the contact and update the index record
                 if(temp1==0){
                   printf("%-4d %-15s%-13s %-30s\n",n1+1,(*addressBook).contacts[j].name,(*addressBook).contacts[j].phone,(*addressBook).contacts[j].email);
                   (*addressBook).index_record[n1]=j;
                   (*addressBook).ir_size++;// Incrementing the size of the index record
                   n1++;// Incrementing the count of matching contacts
                   f1=1;// Setting the flag to indicate that a match was found
               }
               j++;// Incrementing the index to check the next contact
               y--;// Decrementing the count of remaining contacts to check
               }
               // If no matches were found, display a message indicating that the contact was not found
               if(f1==0){
                 printf("contact not found");
                }
            }
            // If the phone number is invalid, display an error message
           else{
             printf("invalid phn no.");
           }
		break;
        }
	    case 3:{
            // Searching by email address
		    char mail[20];
            printf("enter emailid");
            scanf("%s",mail);
            int flag1=validatemail(mail);
            // If the email address is valid, search for matching contacts
            if(flag1==0){
              int z=(*addressBook).contactCount;
              int k=0,temp2,f2=0;
              printf("%-4s %-15s%-13s %-30s\n","SNo.","Name","PhnNo.","EmailId");
              int n2=0;
              // Looping through the contacts to find matches by email address
              while(z!=0){
                 temp2=strcmp(mail,(*addressBook).contacts[k].email);
                 // If a match is found, display the contact and update the index record
                 if(temp2==0){
                    printf("%-4d %-15s%-13s %-30s\n",n2+1,(*addressBook).contacts[k].name,(*addressBook).contacts[k].phone,(*addressBook).contacts[k].email);
                    (*addressBook).index_record[n2]=k;
                    (*addressBook).ir_size++;// Incrementing the size of the index record
                    n2++;// Incrementing the count of matching contacts
                    f2=1;// Setting the flag to indicate that a match was found
                } 
              k++;// Incrementing the index to check the next contact
              z--;// Decrementing the count of remaining contacts to check
             }
             // If no matches were found, display a message indicating that the contact was not found
             if(f2==0){
               printf("contact not found");
             }
            }
            // If the email address is invalid, display an error message
            else{
              printf("invalid emailid or duplicate emailid");
            }
		    break;
       }
       default:
          printf("invalid input\n");
    }
}

// Function to edit an existing contact
void edit_contact(struct AddressBook *addressBook)
{
    // Checking if there are any contacts to edit
    if((*addressBook).contactCount==0){
        printf("No contacts found\n");
        return;
    }
   int choice;
   // Calling the search_contact function to display the list of contacts and get the user's choice
   search_contact(addressBook);
   // Looping until a valid serial number is entered for the contact to edit
   while(1){
     printf("Enter the serial number of the contact to edit: ");
     scanf("%d", &choice);
     // Checking if the entered serial number is valid (within the range of available contacts)
     if(choice<1||choice>(*addressBook).ir_size){
       printf("invalid input");
     }
     else{
        break;
     }
   }
   // Displaying the selected contact's details before editing
    printf("%-4s %-15s%-13s %-30s\n","SNo.","Name","PhnNo.","EmailId");
    printf("%-4d %-15s%-13s %-30s\n",choice,(*addressBook).contacts[(*addressBook).index_record[choice-1]].name,(*addressBook).contacts[(*addressBook).index_record[choice-1]].phone,(*addressBook).contacts[(*addressBook).index_record[choice-1]].email);
    int ch;
    // Looping to display the edit menu and get the user's choice for editing the contact's details
    while(1){
        printf("\nDisplay Menu:\n");
	    printf("1. Edit by name\n");
	    printf("2. Edit by no.\n");
	    printf("3. Edit by emailid\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &ch);
        switch (ch){
          case 1:{
            // Editing the contact's name
             char name[20];
             printf("enter new name:");
             scanf("%s",name);
             strcpy((*addressBook).contacts[(*addressBook).index_record[choice-1]].name,name);
             break;
         }
         case 2:{
            // Editing the contact's phone number
             char phn[20];
             while(1){
                printf("enter new phn no.:");
                scanf("%s",phn);
                int flag=validatephn(phn);
                int t=duplicatephn(addressBook,phn);
                // Checking if the new phone number is valid and not a duplicate before updating the contact's details
                if(flag==0&&t==0){
                    strcpy((*addressBook).contacts[(*addressBook).index_record[choice-1]].phone,phn);
                    break;
                }
                // If the phone number is invalid or a duplicate, display an error message
                else
                    printf("Invalid phone number\n");
             }
            break;
        }
        case 3:{
            // Editing the contact's email address
            char mail[20];
            while(1){
                printf("enter new emailid:");
                scanf("%s",mail);
                int flag=validatemail(mail);
                int t=duplicatemail(addressBook,mail);
                // Checking if the new email address is valid and not a duplicate before updating the contact's details
                if(flag==0&&t==0){
                    strcpy((*addressBook).contacts[(*addressBook).index_record[choice-1]].email,mail);
                    break;
                }
                // If the email address is invalid or a duplicate, display an error message
                else
                    printf("Invalid email\n");
            }
            break;
        }
        case 4:
           // Exiting the edit menu
           return;
        default:
            printf("invalid input\n");
     }
    }

}

// Function to delete a contact
void delete_contact(struct AddressBook *addressBook)
{
  // Checking if there are any contacts to delete
  if((*addressBook).contactCount==0){
        printf("No contacts found\n");
        return;
    }
   int choice;
   // Calling the search_contact function to display the list of contacts and get the user's choice for deletion
   search_contact(addressBook);
   // Looping until a valid serial number is entered for the contact to delete
   while(1){
     printf("Enter the serial number of the contact to delete: ");
     scanf("%d", &choice);
     // Checking if the entered serial number is valid (within the range of available contacts)
     if(choice<1||choice>(*addressBook).ir_size){
       printf("invalid input");
     }
     else{
        break;
     }
    }
    // Displaying the selected contact's details before deletion
    printf("%-4s %-15s%-13s %-30s\n","SNo.","Name","PhnNo.","EmailId");
    printf("%-4d %-15s%-13s %-30s\n",choice,(*addressBook).contacts[(*addressBook).index_record[choice-1]].name,(*addressBook).contacts[(*addressBook).index_record[choice-1]].phone,(*addressBook).contacts[(*addressBook).index_record[choice-1]].email);
    char ch;
    // Looping to confirm the deletion of the selected contact
    while(1){
       printf("Are you sure you want to delete this contact? (Y/N): ");
       scanf(" %c",&ch);
       // If the user confirms deletion, remove the contact from the address book and update the contact count
       if(ch=='Y'||ch=='y'){
          int index=(*addressBook).index_record[choice-1];
          for(int i=index;i<(*addressBook).contactCount-1;i++){
              (*addressBook).contacts[i]=(*addressBook).contacts[i+1];// Shifting contacts
          }
          (*addressBook).contactCount--;
          printf("Contact deleted successfully.\n");
          break;
       }
       // If the user cancels deletion, display a cancellation message and exit the loop
       else if(ch=='N'||ch=='n'){
          printf("Deletion cancelled.\n");
          break;
       }
       else{
          printf("Invalid input. Please enter Y or N.\n");
       }
    }

}

// Function to list all contacts
void list_contacts(struct AddressBook *addressBook)
{
    // Checking if there are any contacts to list
    if((*addressBook).contactCount==0){
        printf("No contacts found\n");
        return;
   }
   int sno=1;
   printf("%-4s %-15s %-13s %-30s\n","SNo.","Name","Phone No.","EmailId");
   int x=(*addressBook).contactCount;
   // Looping through the contacts and displaying their details in a formatted manner
   while(x!=0){
      printf(" %-4d %-15s %-13s %-30s\n",sno,(*addressBook).contacts[sno-1].name,(*addressBook).contacts[sno-1].phone,(*addressBook).contacts[sno-1].email);
      sno++;
      x--;
    }
}

//Function to save contacts
void save_contacts(struct AddressBook *addressBook) {
    // Opening the file "database.csv" in write mode to save the contacts
    FILE *fp = fopen("database.csv", "w");
    int x=(*addressBook).contactCount;
    int i=0;
    // Looping through the contacts and writing their details to a file
    while(x!=0){ 
        fprintf(fp, "%s,%s,%s\n", (*addressBook).contacts[i].name, (*addressBook).contacts[i].phone, (*addressBook).contacts[i].email);
        x--;// Decrementing the count of remaining contacts to save
        i++;// Incrementing the index to save the next contact
    }
    fclose(fp);// Closing the file after saving all contacts
}

//Function to load saved contacts from file
void load_contacts(struct AddressBook *addressBook) {
    // Opening the file "database.csv" in read mode to load the saved contacts
    FILE *fp = fopen("database.csv", "r");
    // Checking if the file exists and is accessible
    if (fp == NULL) {
        printf("No existing contacts found");
        return;
    }
    // Looping through the file and reading the contact details into the address book structure
    while (fscanf(fp,"%[^,],%[^,],%[^\n]\n", (*addressBook).contacts[(*addressBook).contactCount].name, (*addressBook).contacts[(*addressBook).contactCount].phone, (*addressBook).contacts[(*addressBook).contactCount].email) == 3) {
        char *email = (*addressBook).contacts[(*addressBook).contactCount].email;
        char*s=strchr(email,'\n');
        if(s){
          s='\0';
        }
        (*addressBook).contactCount++;// Incrementing the contact count for each successfully loaded contact
    }
    fclose(fp);// Closing the file after loading all contacts
}
