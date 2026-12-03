#include "inverted_search.h"

/* checks every line is of the form  #...;#  */
static int is_db_file(FILE *fp)
{
    char line[2048];
    int lines = 0;

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        int len = strlen(line);

        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
            line[--len] = '\0';

        if (len < 2 || line[0] != '#' || line[len - 1] != '#')
            return 0;

        lines++;
    }

    return lines > 0;          /* an empty file is not a database */
}

/* remove a file name from the file list, if it is there */
static void remove_from_flist(Flist **head, const char *name)
{
    Flist *cur = *head, *prev = NULL;

    while (cur != NULL)
    {
        if (strcmp(cur->file_name, name) == 0)
        {
            if (prev == NULL)
                *head = cur->link;
            else
                prev->link = cur->link;

            free(cur);
            return;
        }
        prev = cur;
        cur = cur->link;
    }
}

int update_db(Flist **head)
{
    char name[50];
    char line[2048];

    printf("Enter the database file name: ");
    scanf("%49s", name);

    FILE *fp = fopen(name, "r");
    if (fp == NULL)
    {
        printf("ERROR : CANNOT OPEN %s\n", name);
        return FAILURE;
    }

    /* 1st pass: is it really a database file? */
    if (!is_db_file(fp))
    {
        printf("ERROR : %s is not a database file\n", name);
        fclose(fp);
        return FAILURE;
    }

    rewind(fp);

    for (int i = 0; i < 27; i++)
        arr[i].index = i;

    /* 2nd pass: restore the entries */
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        char *tok = strtok(line, ";\r\n");          /* "#index" */
        if (tok == NULL) continue;

        int index = atoi(tok + 1);
        if (index < 0 || index > 26)
        {
            printf("ERROR : bad index in %s\n", name);
            fclose(fp);
            return FAILURE;
        }

        char *word = strtok(NULL, ";\r\n");
        char *fc   = strtok(NULL, ";\r\n");
        if (word == NULL || fc == NULL)
        {
            printf("ERROR : corrupted entry in %s\n", name);
            fclose(fp);
            return FAILURE;
        }

        mainnode *new_main = malloc(sizeof(mainnode));
        if (new_main == NULL)
        {
            fclose(fp);
            return FAILURE;
        }

        strncpy(new_main->word, word, sizeof(new_main->word) - 1);
        new_main->word[sizeof(new_main->word) - 1] = '\0';
        new_main->file_count = atoi(fc);
        new_main->sublink = NULL;
        new_main->link = NULL;

        /* read file_count pairs of  filename;count  */
        subnode *last_sub = NULL;
        for (int k = 0; k < new_main->file_count; k++)
        {
            char *fname = strtok(NULL, ";\r\n");
            char *cnt   = strtok(NULL, ";\r\n");
            if (fname == NULL || cnt == NULL)
            {
                printf("ERROR : corrupted entry in %s\n", name);
                fclose(fp);
                return FAILURE;
            }

            subnode *new_sub = malloc(sizeof(subnode));
            if (new_sub == NULL)
            {
                fclose(fp);
                return FAILURE;
            }

            strncpy(new_sub->filename, fname, sizeof(new_sub->filename) - 1);
            new_sub->filename[sizeof(new_sub->filename) - 1] = '\0';
            new_sub->word_count = atoi(cnt);
            new_sub->link = NULL;

            if (last_sub == NULL)
                new_main->sublink = new_sub;
            else
                last_sub->link = new_sub;
            last_sub = new_sub;

            /* this file is already indexed, so Create must not index it again */
            remove_from_flist(head, fname);
        }

        /* append the main node at the end of its bucket */
        if (arr[index].link == NULL)
            arr[index].link = new_main;
        else
        {
            mainnode *temp = arr[index].link;
            while (temp->link != NULL)
                temp = temp->link;
            temp->link = new_main;
        }
    }

    fclose(fp);
    return SUCCESS;
}