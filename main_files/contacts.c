#include <stdio.h>
#include <stdlib.h>
#include "contacts.h"

void list_in(ListofContacts *list) {  /*starts an empty list for the xontacts*/
    list->items = NULL;
    list->count=0;
    list->capacity=0;
}

int list_add(ListofContacts *list, Contact c) { /*adds new contact, if there's no room, grows it*/
    if (list->count==list->capacity) { /*if there's no capacity left, create a new capacity.*/
        int new_cap;
        Contact *newarray; /*address of the new array*/
        if(list->capacity==0) {
            new_cap=4;
        } else {
            new_cap=list->capacity*2;
        }
        newarray= malloc(new_cap*sizeof(Contact)); /*memory allocation asking for room. sizeof(Contact is how many bites Contact uses.  )*/
        if(newarray==NULL) return 0; /*malloc returns NULL if there's no room, therefore return 0*/

        for(int i=0;i<list->count;i++) { /*copying attributes from items to newarray*/
            newarray[i]= list->items[i];
        }
        if(list->items!=NULL) { /*after we copied everything from items to newarray, items should be empty, if not, free it*/
            free(list->items);
        }
        list->items = newarray; /*using everything we copied inside of newarray*/
        list->capacity = new_cap; /*if there's new room given, make it known.*/
    }
    list->items[list->count]=c; /*store everything back*/
    list->count++; /*increment count by 1*/
    return 1;
        
}

int list_remove(ListofContacts *list, int id) { /*removes a contact from their id*/
    int s=-1;
    for(int i=0; i<list->count; i++) {
        if(list->items[i].id==id) { 
            s=i; /*memorize which index contact will be removed*/
            break;
        }
    }
    if (s==-1) return 0; /*couldn't find any contact with the given ID*/

    for(int i=s; i<list->count-1; i++) {
        list->items[i]=list->items[i+1]; /*pull the next contact 1 index back onward from the removed contact*/
    }
    list->count--;
    return 1;
}

void list_free(ListofContacts *list) {  /*resets every value to 0 and items to null, meant for using when the program ends*/
    free(list->items);
    list->items=NULL;
    list->count=0;
    list->capacity=0;
}

void print_contact(Contact *c){ /*prints a contact*/
    printf("Email: %50s\n", c->email);
    printf("First name: %s\n", c->name.first);
    printf("Last name: %s\n", c->name.last);
    printf("Job: %30s\n", c->job);
    printf("Country: %30s\n", c->address.country);
    printf("City: %30s\n", c->address.city);
    printf("Street: %60s\n", c->address.street);
    printf("Phone number: %30s\n", c->phone);
    printf("Category: (1 for FAMILY, 2 for COLLEAGUE, 3 for FRIEND, 4 for CUSTOMER, 5 for OTHER) %d\n", c->category);
    printf("ID: %d\n", c->id);
}
