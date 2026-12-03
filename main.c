#include "inverted_search.h"

int main(int argc, char *argv[])
{
    Flist *head = NULL;

    int create_flag = 0;    /* 1 after Create Database succeeds */
    int update_flag = 0;    /* 1 after Update Database succeeds */
    int save_flag   = 0;    /* 1 after Save Database succeeds   */

    if (validate_args(argc, argv, &head) == SUCCESS)
    {
        printf("Arguments successfully validated\n");
    }
    else
    {
        return FAILURE;
    }

    int option = 0;

    while (option != 6)
    {
        printf("\n1.Create Database\n");
        printf("2.Display Database\n");
        printf("3.Search Database\n");
        printf("4.Update Database\n");
        printf("5.Save Database\n");
        printf("6.Exit\n");

        printf("Enter your choice: ");
        if (scanf("%d", &option) != 1)
        {
            while (getchar() != '\n');      /* clear bad input like letters */
            option = 0;
            printf("Invalid input, enter a number\n");
            continue;
        }

        switch (option)
        {
            case 1:     /* Create */
                if (create_flag)
                {
                    printf("Database is already created, cannot create twice\n");
                }
                else if (create_db(&head) == SUCCESS)
                {
                    create_flag = 1;
                    save_flag = 0;          /* new data, so saving is allowed again */
                    printf("Database Created Successfully\n");
                }
                break;

            case 2:     /* Display */
                if (!create_flag && !update_flag)
                {
                    printf("Database is empty, create or update it first\n");
                }
                else if (display_db(arr) == SUCCESS)
                {
                    printf("Display Successfully\n");
                }
                break;

            case 3:     /* Search */
                if (!create_flag && !update_flag)
                {
                    printf("Database is empty, create or update it first\n");
                }
                else
                {
                    search_db(arr);
                }
                break;

            case 4:     /* Update */
                if (create_flag)
                {
                    printf("Update is not allowed after Create Database\n");
                }
                else if (update_flag)
                {
                    printf("Database is already updated, cannot update twice\n");
                }
                else if (update_db(&head) == SUCCESS)
                {
                    update_flag = 1;
                    save_flag = 0;
                    printf("Database Updated Successfully\n");
                }
                break;

            case 5:     /* Save */
                if (!create_flag && !update_flag)
                {
                    printf("Nothing to save, create or update the database first\n");
                }
                else if (save_flag)
                {
                    printf("Database is already saved, cannot save twice\n");
                }
                else if (save_db(arr) == SUCCESS)
                {
                    save_flag = 1;
                    printf("Database Saved Successfully\n");
                }
                break;

            case 6:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid option\n");
                break;
        }
    }

    return SUCCESS;
}