/***************************************************************************************************************************************************
*Author         :Emertxe(http://www.emertxe.com)
*Date           :Mon 22 May 2017 14:04:05 IST
*File           :create_database.c
*Title          :To create the database
*Description    :The list of the files can be provided by storing all the file names in another file, FileList the names of the files which 
		:are to be documented are provided by this file. When a file is added or removed, FileList is changed accordingly.
		:So read the file names and start indexing.
****************************************************************************************************************************************************/
/*#include "inverted_search.h"

extern word *hash_table[SIZE];

void create_database(FILE *filelist) {
    if (filelist == NULL) {
        printf("Error: File list pointer is NULL.\n");
        return;
    }

    char filename[FILE_SIZE];
    while (fscanf(filelist, "%49s", filename) == 1) {
        FILE *fp = fopen(filename, "r");
        if (fp == NULL) {
            printf("Warning: Could not open file %s. Skipping...\n", filename);
            continue;
        }

        // Read all words and index into hash table based on starting char
        char buffer[WORD_SIZE];
        while (fscanf(fp, "%49s", buffer) == 1) {
            int idx = get_hash_index(buffer);
            hash_table[idx] = store_word(buffer, filename, hash_table[idx]);
        }
        fclose(fp);
    }
}
*/
#include "inverted_search.h"

extern word *hash_table[SIZE];

void create_database_from_file(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    char buffer[WORD_SIZE];
    while (fscanf(fp, "%49s", buffer) == 1) {
        int idx = get_hash_index(buffer);
        hash_table[idx] = store_word(buffer, filename, hash_table[idx]);
    }

    fclose(fp);
    printf("Database created successfully for %s\n", filename);
}

void create_database(FILE *filelist) {
    if (filelist == NULL) return;

    char filename[FILE_SIZE];
    // Reads file names line-by-line if a file-list is provided
    while (fscanf(filelist, "%49s", filename) == 1) {
        create_database_from_file(filename);
    }
}
