#include "inverted_search.h"
hash_t arr[27] = {0};
int create_db(Flist **head)
{
    Flist *File_temp = *head;
    
    for(int i = 0; i < 27; i++)
    arr[i].index = i;

    while(File_temp != NULL)
    {
        char words[100];
        FILE *fp = fopen(File_temp->file_name, "r");                                 
        if (fp == NULL)
        {
            printf("ERROR : CANNOT OPEN %s\n", File_temp->file_name);
            fclose(fp);
            return FAILURE;
        }

        while(fscanf(fp,"%49s",words) == 1)
        {
            int index;

            if (isalpha((unsigned char)words[0]))
            index = tolower((unsigned char)words[0]) - 'a';
            else
            index = 26;

            if(arr[index].link == NULL)
            {
                mainnode *New_Mainnode = malloc(sizeof(mainnode));
                if(New_Mainnode == NULL)
                {
                    fclose(fp);
                    return FAILURE;
                }

                strcpy(New_Mainnode->word,words);
                New_Mainnode->file_count = 1;
                New_Mainnode->sublink = NULL;
                New_Mainnode->link = NULL;

                subnode *New_Subnode = malloc(sizeof(subnode));
                if(New_Subnode == NULL)
                {
                    fclose(fp);
                    return FAILURE;
                }

                strcpy(New_Subnode->filename,File_temp->file_name);
                New_Subnode->word_count = 1;
                New_Subnode->link = NULL;

                New_Mainnode->sublink = New_Subnode;

                if(arr[index].link != NULL)
                {
                    mainnode *temp = arr[index].link;
                    while(temp->link != NULL)
                    temp = temp->link;

                    temp->link = New_Mainnode;
                }
                else
                arr[index].link = New_Mainnode;

            }
            else
            {
                int main_flag = 0;
                mainnode *main_temp = arr[index].link;
                while(main_temp != NULL)
                {
                    if(strcmp(main_temp->word, words) == 0)
                    {
                        int Sub_flag = 0;
                        subnode *sub_temp = main_temp->sublink;
                        subnode *last = NULL;

                        while (sub_temp != NULL)
                        {
                            if (strcmp(sub_temp->filename, File_temp->file_name) == 0)
                            {
                                sub_temp->word_count++;         /* same word, same file */
                                Sub_flag = 1;
                                break;
                            }
                            last = sub_temp;
                            sub_temp = sub_temp->link;
                        }

                        if (Sub_flag == 0)                      /* same word, new file */
                        {
                            subnode *New_subnode = malloc(sizeof(subnode));
                            if (New_subnode == NULL)
                            {
                                fclose(fp);
                                return FAILURE;
                            }

                            strcpy(New_subnode->filename, File_temp->file_name);
                            New_subnode->word_count = 1;
                            New_subnode->link = NULL;

                            last->link = New_subnode;           /* not sub_temp, it is NULL here */
                            main_temp->file_count++;
                        }

                        main_flag = 1;
                        break;
                    }

                    main_temp = main_temp->link;
                }

                if(main_flag == 0)
                {
                    mainnode *New_Mainnode = malloc(sizeof(mainnode));
                    if(New_Mainnode == NULL)
                    {
                        fclose(fp);
                        return FAILURE;
                    }

                     strcpy(New_Mainnode->word,words);
                    New_Mainnode->file_count = 1;
                    New_Mainnode->sublink = NULL;
                    New_Mainnode->link = NULL;

                    subnode *New_Subnode = malloc(sizeof(subnode));
                    if(New_Subnode == NULL)
                    {
                        fclose(fp);
                        return FAILURE;
                    }

                    strcpy(New_Subnode->filename,File_temp->file_name);
                    New_Subnode->word_count = 1;
                    New_Subnode->link = NULL;

                    New_Mainnode->sublink = New_Subnode;

                    if(arr[index].link != NULL)
                    {
                        mainnode *temp = arr[index].link;
                        while(temp->link != NULL)
                        temp = temp->link;

                        temp->link = New_Mainnode;
                    }
                    else
                    arr[index].link = New_Mainnode;
                }
            }
        }

        File_temp = File_temp->link;
        fclose(fp);
    }

    return SUCCESS;
}
