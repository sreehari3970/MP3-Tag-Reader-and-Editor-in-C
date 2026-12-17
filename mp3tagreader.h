#include<stdio.h>
#include<string.h>
#include<stdlib.h>

void print_help();
void view_details(FILE *fp);
void edit_tag(FILE *fp, char *key ,char *file_name);

void big_to_little(unsigned char *str);
void little_to_big(unsigned char *str);
int synchsafe_to_num(unsigned char *str);
char *num_to_synchsafe(unsigned int num);
int string_to_num(unsigned char *str);
char *num_to_string(unsigned int num);