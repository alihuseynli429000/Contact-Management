#ifndef CONTACTS_H
#define CONTACTS_H

#define NAME 30
#define ADDRESS 60
#define PHONE 20
#define EMAIL 50

typedef enum {FAMILY=1, COLLEAGUE, FRIEND, CUSTOMER, OTHER} Category;

typedef struct{
    char first[NAME];
    char last[NAME];
} Name;
typedef struct{
    char country[NAME];
    char city[NAME];
    char street[ADDRESS];
} Address;

typedef struct {
    char email[EMAIL];
    Name name;
    char job[NAME];
    Address address;
    char phone[PHONE];
    Category category;
    int id;
} Contact;

typedef struct {
    Contact *items;
    int count;
    int capacity;
} ListofContacts;

void list_in(ListofContacts *list);
int list_add(ListofContacts *list, Contact c);
int list_remove(ListofContacts *list, int id);
void list_free(ListofContacts *list);
void print_contact(Contact *c);

#endif