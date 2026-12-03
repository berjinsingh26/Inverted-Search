#include "inverted_search.h"

int display_db(hash_t *arr)
{
    int found = 0;

    printf("\n%-6s %-20s %-6s %-6s %s\n", "Index", "Word", "Files", "Total", "File (count)");
    printf("--------------------------------------------------------------------\n");

    for (int i = 0; i < 27; i++)
    {
        mainnode *main_temp = arr[i].link;

        while (main_temp != NULL)
        {
            found = 1;

            int total = 0;
            subnode *s = main_temp->sublink;
            while (s != NULL)
            {
                total += s->word_count;
                s = s->link;
            }

            printf("[%2d]   %-20s %-6d %-6d", i, main_temp->word,
                   main_temp->file_count, total);

            s = main_temp->sublink;
            while (s != NULL)
            {
                printf(" %s(%d)", s->filename, s->word_count);
                s = s->link;
            }
            printf("\n");

            main_temp = main_temp->link;
        }
    }

    if (!found)
    {
        printf("Database is empty. Create the database first.\n");
        return FAILURE;
    }

    return SUCCESS;
}