#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "storage.h"
#include "garbage_input.h"
#include "contacts.h"

int save_contacts(ListofContacts *list) {
    FILE *f=fopen("contacts.txt","w");
    if(f==NULL) return 0; /*if theres nothing return 0*/

    for(int i=0; i<list->count; i++) {
        Contact *c=&list->items[i]; /*pointer so we don't write list->items everytime*/

        if(fprintf(f,"%d\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%d\n",
            c->id,c->name.first,c->name.last,c->phone,c->email,
            c->job,c->address.country,c->address.city,
            c->address.street,c->category)<0) {
            fclose(f); /*similar to printf but printing everything inside of the file we createfd*/
            return 0;
        }
    }

    return fclose(f)==0;
}

int read_field(FILE *f, char *buf, int size) {
    char line[ADDRESS+2];

    if(!read_from(f,line,sizeof(line))) return 0;

    int len=strlen(line);
    if(len>=size) return 0;

    strcpy(buf,line);
    return 1;
}

int load_contacts(ListofContacts *list) {

    FILE *f=fopen("contacts.txt","a");
    if(f==NULL) return 0;
    if(fclose(f)!=0) return 0;

    f=fopen("contacts.txt","r");
    if(f==NULL) return 0;

    char id[20];

    while(read_from(f,id,sizeof(id))) {
        Contact c={0};
        char category[2];

        int valid=1;

        for(int i=0; id[i]!='\0'; i++) {
            if(id[i]<'0' || id[i]>'9') valid=0; /*if there's digits in the id as there should be, valid=0*/
        }

        if(!valid || strlen(id)>9 || /*everything in the struct*/
           !read_field(f,c.name.first,NAME) ||
           !read_field(f,c.name.last,NAME) ||
           !read_field(f,c.phone,PHONE) ||
           !read_field(f,c.email,EMAIL) ||
           !read_field(f,c.job,NAME) ||
           !read_field(f,c.address.country,NAME) ||
           !read_field(f,c.address.city,NAME) ||
           !read_field(f,c.address.street,ADDRESS) ||
           !read_field(f,category,2)) {

            fclose(f);
            return 0;
        }

        c.id=atoi(id); /*convert from string to integer*/
        c.category=atoi(category);

        for(int i=0; i<list->count; i++) {
            if(list->items[i].id==c.id) valid=0;
        }

        if(!valid /*1!=0*/|| c.id<1 || c.category<FAMILY ||
           c.category>OTHER || !IsvalidPhone(c.phone) ||
           !IsvalidEmail(c.email)) {

            fclose(f);
            return 0;
        }

        if(!list_add(list,c)) {
            fclose(f);
            return 0;
        }
    }

    int ok=feof(f); /*file end of file*/
    fclose(f);

    return ok;
}