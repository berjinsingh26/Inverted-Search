#include "inverted_search.h"

int save_db(hash_t *arr)
{
    char name[50];

    printf("Enter the file name to save the database: ");
    scanf("%49s", name);

    FILE *fp = fopen(name, "w");
    if (fp == NULL)
    {
        printf("ERROR : CANNOT OPEN %s\n", name);
        return FAILURE;
    }

    for (int i = 0; i < 27; i++)
    {
        mainnode *main_temp = arr[i].link;

        while (main_temp != NULL)
        {
            fprintf(fp, "#%d;%s;%d;", i, main_temp->word, main_temp->file_count);

            subnode *s = main_temp->sublink;
            while (s != NULL)
            {
                fprintf(fp, "%s;%d;", s->filename, s->word_count);
                s = s->link;
            }
            fprintf(fp, "#\n");

            main_temp = main_temp->link;
        }
    }

    fclose(fp);
    printf("Database saved to %s\n", name);
    return SUCCESS;
}