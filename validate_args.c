#include "inverted_search.h"
int is_duplicate(Flist *head, char *name)
{
    while (head)
    {
        if (strcmp(head->file_name, name) == 0)
            return 1;
        head = head->link;
    }
    return 0;
}

int insert_file_last(Flist **head, char *name)
{
    Flist *new = malloc(sizeof(Flist));
    if (new == NULL)
        return FAILURE;

    strcpy(new->file_name, name);                   // length is already checked in validate_args
    new->link = NULL;

    if (*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    Flist *temp = *head;
    while (temp->link)
        temp = temp->link;
    temp->link = new;
    return SUCCESS;
}

int validate_args(int argc, char *argv[], Flist **head)
{
    int count = 0;                                  // number of valid files added

    if (argc < 2)                                   // step 1: at least one file must be passed
    {
        printf("Error: No valid number of arguments is passed\n");
        return FAILURE;
    }

    for (int i = 1; i < argc; i++)
    {
        /* step 2: check .txt extension */
        char *ext = strrchr(argv[i], '.');
        if (ext == NULL || ext == argv[i] || strcmp(ext, ".txt") != 0)
        {
            printf("Error: %s is not a .txt file\n", argv[i]);
            continue;                               // print error and check the next file
        }

        /* file name must fit in file_name[30] */
        if (strlen(argv[i]) >= sizeof(((Flist *)0)->file_name))
        {
            printf("Error: %s file name is too long (max 29 characters)\n", argv[i]);
            continue;
        }

        /* step 3: check file is present */
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL)
        {
            printf("Error: %s file is not present\n", argv[i]);
            continue;
        }

        /* step 4: check file has contents */
        fseek(fp, 0, SEEK_END);
        if (ftell(fp) <= 0)                         // size 0 (or ftell error) means empty
        {
            printf("Error: %s file is empty\n", argv[i]);
            fclose(fp);
            continue;
        }
        fclose(fp);

        /* step 5: check duplicate in the list */
        if (is_duplicate(*head, argv[i]))
        {
            printf("Error: %s is a duplicate file\n", argv[i]);
            continue;
        }

        /* step 6: add to the list */
        if (insert_file_last(head, argv[i]) != SUCCESS)
        {
            printf("Error: Memory allocation failed\n");
            return FAILURE;
        }
        count++;
    }

    if (count == 0)                                 // nothing valid was added
    {
        printf("Error: No valid files to process\n");
        return FAILURE;
    }
    return SUCCESS;
}