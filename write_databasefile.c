/***************************************************************************************************************************************************
*Author         :Emertxe(http://www.emertxe.com)
*Date           :Mon 22 May 2017 14:20:10 IST
*File           :write_datbasefile.c
*Title          :Saves the details into the file
*Description    :All the files are opened and read. Words are listed. Now this list is to be stored. 
		:For this a new file “DatabaseFile” is created and opened in write mode. 
		:Now the words along with filelist (each node contents) are written to the Database file. 
		:In the file also the word should be written in sorted order. 
		:After that the file is closed properly.
****************************************************************************************************************************************************/
#include "inverted_search.h"

void write_databasefile(word *wordlist, FILE *databasefile) {
    if (databasefile == NULL) return;

    word *w_curr = wordlist;
    while (w_curr != NULL) {
        fprintf(databasefile, "%s;%d;", w_curr->word_name, w_curr->file_count);
        file *f_curr = w_curr->sub_link;
        while (f_curr != NULL) {
            fprintf(databasefile, "%s;%d;", f_curr->file_name, f_curr->word_count);
            f_curr = f_curr->link;
        }
        fprintf(databasefile, "#\n");
        w_curr = w_curr->link;
    }
}

