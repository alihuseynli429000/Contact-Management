#include <stdio.h>
#include "contacts.h"
#include "garbage_input.h"

void create_contact(ListofContacts *list) { /*creating a new contact*/
    Contact c={0}; /*set everything to 0*/

    c.id=1; /*creating IDs automatically for the new added contacts 1,2,3,4,5.....*/
    for(int i=0; i<list->count; i++) {
        if(list->items[i].id>=c.id) {
            c.id=list->items[i].id+1;
        }
    }

    read_text("First name: ",c.name.first,NAME); /*ask every attribute about the contact*/
    read_text("Last name: ",c.name.last,NAME);
    read_phone("Phone: ",c.phone,PHONE);
    read_email("Email: ",c.email,EMAIL);
    read_text("Job: ",c.job,NAME);
    read_text("Country: ",c.address.country,NAME);
    read_text("City: ",c.address.city,NAME);
    read_text("Street: ",c.address.street,ADDRESS);

    printf("1. Family  2. Colleague  3. Friend  4. Customer  5. Other\n");
    c.category=read_int("Category: ",FAMILY,OTHER); /*what category is the newly added contact*/

    if(list_add(list,c)) {
        printf("Contact added. ID: %d\n",c.id);
    } else {
        printf("Not enough memory to add the contact.\n");
    }
}

void show_contacts(ListofContacts *list) {
    if(list->count==0) {
        printf("No contacts\n");
        return;
    }

    for(int i=0; i<list->count; i++) {
        printf("\n");
        print_contact(&list->items[i]); /*showing the contafts*/
    }
}

int main(void) {
    ListofContacts list;
    list_in(&list);

    while(1) {
        printf("CONTACT MANAGEMENT\n");
        printf("1. Add a contact\n");
        printf("2. Show contacts\n");
        printf("3. Show total contacts\n");
        printf("0. Exit\n");

        int choice=read_int("Your choice: ",0,3);

        if(choice==0) break;

        switch(choice) { /*switch cases based on the choice made b ythe user*/
            case 1:
                create_contact(&list);
                break;

            case 2:
                show_contacts(&list);
                break;

            case 3:
                printf("Total contacts: %d\n",list.count);
                break;
        }
    }

    list_free(&list);
    return 0;
}