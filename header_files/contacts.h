#ifndef CONTACTS_H
#define CONTACTS_H

#define NAME 30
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
    char street[NAME];
} Address;

typedef struct {
    Name name;
    char phone[PHONE];
    char email[EMAIL];
    char job[NAME];
    Address adress;
    Category category;
} Contact;

#endif