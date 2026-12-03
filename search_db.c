#include "inverted_search.h"

int search_db(hash_t *arr)
{
    char word[50];

    printf("Enter the word to search: ");
    scanf("%49s", word);

    int index;
    if (isalpha((unsigned char)word[0]))
        index = tolower((unsigned char)word[0]) - 'a';
    else
        index = 26;

    mainnode *main_temp = arr[index].link;

    while (main_temp != NULL)
    {
        if (strcmp(main_temp->word, word) == 0)
        {
            int total = 0;
            subnode *s = main_temp->sublink;
            while (s != NULL)
            {
                total += s->word_count;
                s = s->link;
            }

            printf("\nWord \"%s\" found in %d file(s), %d time(s) in total\n",
                   main_temp->word, main_temp->file_count, total);

            s = main_temp->sublink;
            while (s != NULL)
            {
                printf("  %-20s : %d time(s)\n", s->filename, s->word_count);
                s = s->link;
            }
            return SUCCESS;
        }
        main_temp = main_temp->link;
    }

    printf("Word \"%s\" not found in the database\n", word);
    return FAILURE;
}