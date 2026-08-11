/***************************************************************************************************************************************************
*Author         :Emertxe(http://www.emertxe.com)
*Date           :Mon 22 May 2017 14:20:10 IST
*File           :create_indexlist
*Title          :To create the index list.
*Description    :Before starting 'search phase', open the Database File and read the word structure and store
		:it in a LinkedList. This helps to avoid the overhead of accessing files from file always will be
		:reduced. So open Database file in read mode, read each word& related files info, and store in a
		:LinkedList node. Read till the file is completely converted to LinkedList. Make sure the sorted
		:order is stil maintained.
****************************************************************************************************************************************************/
#include "inverted_search.h"

word* create_indexlist(FILE *index_file, word *index_list) {
    if (index_file == NULL) return index_list;

    char line[512];
    while (fgets(line, sizeof(line), index_file) != NULL) {
        if (line[0] == '#' || strlen(line) < 3) continue;

        char *token = strtok(line, ";");
        if (token == NULL) continue;

        char word_name[WORD_SIZE];
        strncpy(word_name, token, WORD_SIZE);

        token = strtok(NULL, ";");
        if (token == NULL) continue;
        int file_count = atoi(token);

        for (int i = 0; i < file_count; i++) {
            char *fname = strtok(NULL, ";");
            char *fcount_str = strtok(NULL, ";");

            if (fname != NULL && fcount_str != NULL) {
                int count = atoi(fcount_str);
                for (int c = 0; c < count; c++) {
                    index_list = store_word(word_name, fname, index_list);
                }
            }
        }
    }
    return index_list;
}

