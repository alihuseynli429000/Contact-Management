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
        Contact *bigger; /*address of the new array*/
        int *ncap = malloc(new_cap * sizeof(Contact));
        if (bigger==NULL) return 0;
    }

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

}
