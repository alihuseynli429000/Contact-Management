#ifndef GARBAGE_INPUT_H
#define GARBAGE_INPUT_H
#include <stdio.h>
#include <stdbool.h>

bool IsvalidEmail(char *s); /*checks if the written email is valid*/
bool IsvalidPhone(char *s); /*checks if the written phone number is valid*/
int read_from(FILE *f, char *buf, int size);
void read_text(char *prompt, char *buf, int size); /*for when user inputs a name like street, country, or first name*/
int read_int(char *prompt, int min, int max); /*asks for number for phone number and category*/
void read_phone(char *prompt, char *buf, int size);
void read_email(char *prompt, char *buf, int size);

#endif