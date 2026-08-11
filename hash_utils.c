#include "inverted_search.h"

int get_hash_index(char *word_str) {
    if (word_str == NULL || word_str[0] == '\0') return 27;
    
    char ch = word_str[0];
    if (isalpha((unsigned char)ch)) {
        return tolower((unsigned char)ch) - 'a';
    } else if (isdigit((unsigned char)ch)) {
        return 26;
    }
    return 27;
}