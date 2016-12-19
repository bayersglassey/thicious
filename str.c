
// String utility functions

#include "str.h"
#include <string.h>
#include <stdlib.h>

char *strclonen(const char *s, size_t len){
    char *new_s = malloc(sizeof(char) * (len + 1));
    if(s != NULL)memcpy(new_s, s, sizeof(char) * len);
    new_s[len] = '\0';
    return new_s;
}

char *strclone(const char *s){
    size_t len = s == NULL? 0 : strlen(s);
    return strclonen(s, len);
}


