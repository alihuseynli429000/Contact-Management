#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "garbage_input.h"

int read_line_from(FILE *f, char *buf, int size) {
    if (fgets(buf, size, f) == NULL) return 0;   /* nothing left to read */
    int n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n') {
        buf[n - 1] = '\0';                       /* remove the Enter key */
    }
    return 1;
}

int read_int(char *prompt, int min, int max) {
    char buf[50];
    while (1) {
        printf("%s", prompt);
        read_from(stdin, buf, 50);
        /* 1. empty line? 2. every char a digit? 3. atoi, then in range? */
        /* all good: return the number */
        printf("Enter a number from %d to %d\n", min, max);
    }
}