/***************************************************************************************************************************************************
*Author		:Emertxe(http://www.emertxe.com)
*Date		:Mon 22 May 2017 14:00:05 IST
*File		:main.c
*Title		:Driver function
*Description	:This function acts like the driver function for the project inverted search
****************************************************************************************************************************************************/
#include "inverted_search.h"

word *hash_table[SIZE] = {NULL};

void display_database(void) {
    for (int i = 0; i < SIZE; i++) {
        if (hash_table[i] != NULL) {
            printf("[%d]\t", i);
            word *w_curr = hash_table[i];
            while (w_curr != NULL) {
                printf("[%s] %d file/s: ", w_curr->word_name, w_curr->file_count);
                file *f_curr = w_curr->sub_link;
                while (f_curr != NULL) {
                    printf("File:%s %d times ", f_curr->file_name, f_curr->word_count);
                    f_curr = f_curr->link;
                }
                w_curr = w_curr->link;
            }
            printf("\n");
        }
    }
}

int main(void) {
    int choice;
    char continue_option;
    char filename[FILE_SIZE];
    char search_term[WORD_SIZE];

    do {
        printf("\n1. Create DATABASE\n");
        printf("2. Display Database\n");
        printf("3. Update DATABASE\n");
        printf("4. Search\n");
        printf("5. Save DATABASE\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                printf("Enter the file name: ");
                scanf("%s", filename);

                FILE *fp = fopen(filename, "r");
                if (fp == NULL) {
                    printf("Error: File opening failed for %s!\n", filename);
                } else {
                    // Read text content directly and index into the hash table
                    char word_buf[WORD_SIZE];
                    while (fscanf(fp, "%49s", word_buf) == 1) {
                        int idx = get_hash_index(word_buf);
                        hash_table[idx] = store_word(word_buf, filename, hash_table[idx]);
                    }
                    fclose(fp);
                    printf("Database created successfully for %s\n", filename);
                }
                break;
            }
            case 2:
                display_database();
                break;

            case 3: {
                printf("Enter the backup file name: ");
                scanf("%s", filename);
                FILE *backup_fp = fopen(filename, "r");
                if (backup_fp) {
                    for (int i = 0; i < SIZE; i++) {
                        hash_table[i] = create_indexlist(backup_fp, hash_table[i]);
                    }
                    fclose(backup_fp);
                    printf("Database is updated\n");
                } else {
                    printf("Backup file opening failed!\n");
                }
                break;
            }
            case 4: {
                printf("Enter the word you want search: ");
                scanf("%s", search_term);
                int idx = get_hash_index(search_term);
                file *res = search(search_term, hash_table[idx], NULL);
                if (res != NULL) {
                    word *w = hash_table[idx];
                    while (w && strcmp(w->word_name, search_term) != 0) w = w->link;
                    if (w) printf("String %s is present in %d file(s):\n", search_term, w->file_count);
                    display_output(res);
                } else {
                    printf("Word not found.\n");
                }
                break;
            }
            case 5: {
                printf("Enter the file name to save database: ");
                scanf("%s", filename);
                FILE *out_fp = fopen(filename, "w");
                if (out_fp) {
                    for (int i = 0; i < SIZE; i++) {
                        if (hash_table[i] != NULL) {
                            fprintf(out_fp, "#%d;\n", i);
                            write_databasefile(hash_table[i], out_fp);
                        }
                    }
                    fclose(out_fp);
                    printf("Database is saved\n");
                } else {
                    printf("Failed to open output file.\n");
                }
                break;
            }
            default:
                printf("Invalid Choice\n");
        }

        printf("Do you want to continue??? Enter Y/y to continue: ");
        scanf(" %c", &continue_option);
    } while (continue_option == 'Y' || continue_option == 'y');

    return 0;
}
