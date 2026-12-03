#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<ctype.h>

#define FAILURE   -1
#define SUCCESS    0

typedef struct file_node
{
    char file_name[30];
    struct file_node *link;

}Flist;

typedef struct sub_node{
    int word_count;
    char filename[20];
    struct sub_node *link;
    
}subnode;

typedef struct main_node
{
    char word[25];
    int file_count;
    subnode *sublink;
    struct main_node *link;
}mainnode;

typedef struct node {
    int index;
    mainnode *link;
}hash_t;
extern hash_t arr[27];
int validate_args(int argc, char *argv[], Flist **head);
int insert_file_last(Flist **head, char *name);
int create_db(Flist **head);
int search_db(hash_t *arr);
int save_db(hash_t *arr);
int display_db(hash_t *arr);
static int is_db_file(FILE *fp);
int update_db(Flist **head);
static void remove_from_flist(Flist **head, const char *name);

#endif