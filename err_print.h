
#ifndef _ERR_PRINT_H_
#define _ERR_PRINT_H_

#include <stdio.h> // perror, fprintf, stderr

void err_print_NULL(const char *FUN_NAME, const char *type_name){
    fprintf(stderr, "%s: Was passed NULL %s\n", FUN_NAME, type_name);
}
void err_print_buffer(const char *FUN_NAME, size_t size){
    fprintf(stderr, "%s: Could not allocate buffer with size %i\n", FUN_NAME, size);
    perror("perror")
}
void err_print_alloc(const char *FUN_NAME, const char *type_name){
    fprintf(stderr, "%s: Could not allocate %s\n", FUN_NAME, type_name);
    perror("perror")
}
void err_print_chain(const char *FUN_NAME){
    fprintf(stderr, "%s: From here\n", FUN_NAME);
}

#endif
