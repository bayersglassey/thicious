
// String utility functions

#include <string.h> // memmove
#include <stdlib.h> // malloc

#include "str.h"



char *strclonen(const char *s, size_t len){
    char *new_s = malloc(sizeof(char) * (len + 1));
    if(s != NULL)memmove(new_s, s, sizeof(char) * len);
    new_s[len] = '\0';
    return new_s;
}

char *strclone(const char *s){
    size_t len = s == NULL? 0 : strlen(s);
    return strclonen(s, len);
}


