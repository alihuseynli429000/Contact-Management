#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "garbage_input.h"

int read_from(FILE *f, char *buf, int size) {
    if (fgets(buf, size, f) == NULL) return 0; /*nothing is read*/
    int n = strlen(buf); /*checks the length of written line*/
    if (n > 0 && buf[n - 1] == '\n') { 
        buf[n - 1] = '\0'; /*replacing /n with \0*/
    }
    return 1;
}

int read_int(char *prompt, int min, int max) {
    char buf[100];
    while (1) {
        int d=0;
        printf("%s", prompt);
        if(read_from(stdin,buf,100)==0) {
            printf("Nothing was written.\n");
            exit (1);

        }
        for(int i=0; buf[i]!='\0'; i++) {
            if(!isdigit(buf[i])) d=1;
        }
        int len=strlen(buf);
        if(len==0 || len>9) d=1;  /*more than 9 digits may cause overflow*/
        if(d==0) {
            int a= atoi(buf);
            if(a>=min && a<=max) return a;
        }
        printf("Enter a number from %d to %d\n", min, max);
    }
}

void read_text(char *prompt, char *buf, int size) {
    char text[200];
    while(1) {
        printf("%s", prompt);
        if(read_from(stdin, text, 200)==0) {
            printf("Nothing was written. \n");
            exit(1);
        }
        if(strlen(text)>=size) {
            printf("Too long, max %d characters.\n", size-1);
            continue;
        }
        strcpy(buf,text);
        return;
    }
}

bool IsvalidPhone(char *s) {
        int len = strlen(s);
        int r=0;
        if(len>0 && s[0]=='+') r++;
        int d=len-r;
        if(d!=12) return false;
        for(int i=r; i<len; i++) {
            if(!isdigit(s[i])) return false;
        }
        if (s[r] != '9' || s[r+1] != '9' || s[r+2] != '4') return false;
        int q=(s[r+3]-'0')*10+(s[r+4]-'0');
        if(q!=50 && q!=51 && q!=10 && q!=55 && q!=99 && q!=70 && q!=77 && q!=60) return false;

        return true;
}

bool IsvalidEmail(char *s) {
    int len=strlen(s);
    int at=-1;
    int d=-1;
    for(int i=0; s[i]!='\0'; i++) {
        if (s[i]==' ') return false;

        if (s[i]=='@') {
            if (at!=-1) return false;
            at=i; /*memorize the position*/
        }

        if(s[i]=='.') {
            if(i==0 || s[i-1]=='.') return false; /*can't start with a dot*/
            d=i; /*memorize the position*/
        }
    }
    if(at<1 || d<=at+1 || d==len-1) return false; /*both of these lines are for if there's nothign between @ and . because there should be*/
    if(s[at-1]=='.' || s[at+1]=='.') return false;

    return true;
}

void read_phone(char *prompt, char *buf, int size) {
    while(1) {
        read_text(prompt,buf,size);
        if(IsvalidPhone(buf)) return;
        printf("Invalid phone number or format. It should be like the following: 994551231212 or with a +\n");
    }
}

void read_email(char *prompt, char *buf, int size) {
    while(1) {
        read_text(prompt,buf,size);
        if(IsvalidEmail(buf)) return;
        printf("Invalid email or format. It should be like the following ali@gmail.com.\n");
    }
}

