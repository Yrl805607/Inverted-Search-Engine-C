/***************************************************************************************************************************************************
*Author         :Emertxe(http://www.emertxe.com)
*Date           :Mon 22 May 2017 14:15:06 IST
*File           :store_word.c
*Title          :To store the words one by one
*Description    :This function process word by word and stores it in the data base.
****************************************************************************************************************************************************/
#include "inverted_search.h"

word* store_word(char *word_str, char *filename, word *wordlist) {
    if (word_str == NULL || strlen(word_str) == 0) return wordlist;

    word *curr_word = wordlist;
    word *prev_word = NULL;

    // Search if word already exists in the linked list
    while (curr_word != NULL) {
        if (strcmp(curr_word->word_name, word_str) == 0) {
            // Word found, now check file list
            file *curr_file = curr_word->sub_link;
            file *prev_file = NULL;

            while (curr_file != NULL) {
                if (strcmp(curr_file->file_name, filename) == 0) {
                    // File matches: increment word count
                    curr_file->word_count++;
                    return wordlist;
                }
                prev_file = curr_file;
                curr_file = curr_file->link;
            }

            // File not found: append new file sub-node
            file *new_file = (file *)malloc(sizeof(file));
            strncpy(new_file->file_name, filename, FILE_SIZE);
            new_file->word_count = 1;
            new_file->link = NULL;

            if (prev_file != NULL) {
                prev_file->link = new_file;
            } else {
                curr_word->sub_link = new_file;
            }
            curr_word->file_count++;
            return wordlist;
        }
        prev_word = curr_word;
        curr_word = curr_word->link;
    }

    // Word does not exist: create new word node and new sub-node
    word *new_word = (word *)malloc(sizeof(word));
    strncpy(new_word->word_name, word_str, WORD_SIZE);
    new_word->file_count = 1;
    new_word->link = NULL;

    file *new_file = (file *)malloc(sizeof(file));
    strncpy(new_file->file_name, filename, FILE_SIZE);
    new_file->word_count = 1;
    new_file->link = NULL;

    new_word->sub_link = new_file;

    if (prev_word == NULL) {
        return new_word;
    } else {
        prev_word->link = new_word;
        return wordlist;
    }
}


