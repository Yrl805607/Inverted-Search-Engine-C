/***************************************************************************************************************************************************
*Author         :Emertxe(http://www.emertxe.com)
*Date           :Mon 22 May 2017 15:20:15 IST
*File           :string_token.c
*Title          :To generate the tokens.
*Description    :The character string can be tokenized into words . It can be done in the same way, the file is
		:parsed. The non-alphabetic characters can be used as the delimiter.
****************************************************************************************************************************************************/
#include "inverted_search.h"

char* string_token(char *input_string) {
    static char *static_str = NULL;
    if (input_string != NULL) {
        static_str = input_string;
    }
    if (static_str == NULL || *static_str == '\0') {
        return NULL;
    }

    char *start = static_str;
    while (*static_str != '\0' && *static_str != ' ' && *static_str != '\n') {
        static_str++;
    }

    if (*static_str != '\0') {
        *static_str = '\0';
        static_str++;
    }

    return start;
}

