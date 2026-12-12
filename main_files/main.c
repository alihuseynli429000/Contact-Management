#include <stdio.h>
#include <string.h>
#include "contacts.h"

Contact add_contact(int id, char first[], char last[]) {
    Contact c={0};
    c.id=id;
    strcpy(c.name.first, first);
    strcpy(c.name.last, last);
    return c;
}

int main(void) {
    ListofContacts list;
    list_in(&list);
    list_add(&list, add_contact(1, "Ali", "Huseynli")); 
    list_add(&list, add_contact(2, "Murad", "Huseynov"));
    list_add(&list, add_contact(3, "Huseyn", "Imanov"));
    list_add(&list, add_contact(4, "Baba", "Babayev"));
    list_add(&list, add_contact(5, "Elnur", "Yusibov"));

    for(int i=0; i<list.count; i++) {
        print_contact(&list.items[i]);
        printf("\n");
    }

    if (list_remove(&list, 2)) {
        printf("Removed id 2\n");
    }
    if (!list_remove(&list, 99)) {
        printf("No contact with id 99\n");
    }
    printf("Total: %d\n", list.count);

    list_free(&list);
    return 0;
}
