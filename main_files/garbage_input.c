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
        
}