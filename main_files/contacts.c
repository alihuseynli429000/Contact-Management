#include <stdio.h>
#include <stdlib.h>
#include "contacts.h"

void list_in(ListofContacts *list) {  /*starts an empty list for the xontacts*/
    list->items = NULL;
    list->count=0;
    list->capacity=0;
}

int list_add(ListofContacts *list, Contact c) { /*adds new contact, if no room, grow sit*/
    if (list->count==list->capacity) {
        int new_cap;
        Contact *newarray; /*address of the new array*/
        if(list->capacity==0) {
            new_cap=4;
        } else {
            new_cap=list->capacity*2;
        }
        newarray= malloc(new_cap*sizeof(Contact));
        if(newarray==NULL) return 0;

        for(int i=0;i<list->count;i++) {
            newarray[i]= list->items[i];
        }
        if(list->items!=NULL) {
            free(list->items);
        }
        list->items = newarray;
        list->capacity = new_cap;
    }
    list->items[list->count]=c;
    list->count++;
    return 1;
        
}

int list_remove(ListofContacts *list, int id) { /*removes a contact user added from their id*/

}

void list_free(ListofContacts *list) {  /*resets every value to 0 and items to null, meant for using when the program ends*/
    free(list->items);
    list->items=NULL;
    list->count=0;
    list->capacity=0;
}

void print_contact(Contact *c){ /*prints a contact*/
    printf("Email: %50s\n", c->email);
    printf("First name: %30s\n", c->name.first);
    printf("Last name: %30s\n", c->name.last);
    printf("Job: %30s\n", c->job);
    printf("Country: %30s\n", c->address.country);
    printf("City: %30s\n", c->address.city);
    printf("Street: %60s\n", c->address.street);
    printf("Phone number: %30s\n", c->phone);
    printf("Category: (1 for FAMILY, 2 for )")
}
