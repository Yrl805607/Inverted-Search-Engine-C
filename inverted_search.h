#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SIZE 28
#define WORD_SIZE 50
#define FILE_SIZE 50

// Node representing a file where a word occurs
typedef struct file {
    char file_name[FILE_SIZE];
    int word_count;
    struct file *link;
} file;

// Node representing a word in the hash table/index list
typedef struct word {
    char word_name[WORD_SIZE];
    int file_count;
    file *sub_link;
    struct word *link;
} word;

// Function Prototypes matching skeleton files
int get_hash_index(char *word);
word* store_word(char *word_str, char *filename, word *wordlist);
word* read_datafile(FILE *file, word *wordlist, char *filename);
void create_database(FILE *filelist);
void write_databasefile(word *wordlist, FILE *databasefile);
word* create_indexlist(FILE *index_file, word *index_list);
file* search(char *search_word, word *indexlist, file *output_list);
void display_output(file *output_list);
char* string_token(char *input_string);
char* input_from_user(void);
void create_database_from_file(char *filename);

#endif