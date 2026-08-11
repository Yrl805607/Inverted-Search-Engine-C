/***************************************************************************************************************************************************
*Author         :Emertxe(http://www.emertxe.com)
*Date           :Mon 22 May 2017 15:56:15 IST
*File           :search.c
*Title          :To search the words.
*Description    :Each word is now used to search in the linkedlist. The word has to be compared with
		:each word in the linked list. When found, the file details can be retrieved. Since the
		:linkedlist is in sorted order, the complexity of searching the word in the complete list
		:can be avoided. While string comparison, if the word in linkedlist is greater than the
		:word to be search, it shows the word doesnt exists in the list,
****************************************************************************************************************************************************/
#include "inverted_search.h"

file* search(char *search_word, word *indexlist, file *output_list) {
    word *curr_word = indexlist;

    while (curr_word != NULL) {
        if (strcmp(curr_word->word_name, search_word) == 0) {
            return curr_word->sub_link;
        }
        curr_word = curr_word->link;
    }

    return NULL;
}

