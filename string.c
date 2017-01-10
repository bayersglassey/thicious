
#include <stdio.h> // size_t, perror
#include <stdlib.h> // malloc, free

#include "string.h"

/*
    Primary export: struct string
    A string type which stores a char buffer containing a '\0'-terminated string.
    The struct string knows the size of the buffer, and the end of the string.
    The buffer is guaranteed not to be a NULL pointer, so that it's always safe to use
    with strlen, printf, etc which expect non-NULL pointers to '\0'-terminated strings.

    There are functions for guaranteeing a certain buffer size, guaranteeing a certain
    amount of free buffer space (for appending from streams, etc), and trimming the buffer
    to fit the string exactly.

*/


const char *empty_string = "";

struct string {
    size_t size; // size of buffer
    char *data;
    char *data_end; // TODO
};

int string_init(struct string *ptr, size_t size){
    // returns 0 on success, -1 on failure
    if(ptr==NULL){
        fprintf(stderr, "Cannot initialize NULL struct string. Size: %i\n", size);
        return -1;
    }
    if(size<0){
        fprintf(stderr, "Cannot initialize struct string with negative size: %i\n", size);
        goto fail;
    }
    ptr->size=size;
    if(size>0){
        ptr->data = malloc(size);
        if(ptr->data == NULL){
            fprintf(stderr, "Could not allocate buffer for struct string with size: %i\n", size);
            perror("Error");
            goto fail;
        }
        ptr->data[0] = '\0';
    }else{
        ptr->data = empty_string;
    }
    return 0;
fail:
    ptr->size=0;
    ptr->data = empty_string;
    return -1;
}

void string_cleanup(struct string *ptr){
    if(ptr==NULL)return;
    if(ptr->size>0)free(ptr->data);
}

struct string *string_create(size_t size){
    // returns pointer on success, NULL on failure
    struct string *ptr = malloc(sizeof(struct string));
    if(ptr==NULL){
        fprintf(stderr, "Could not allocate struct string. Size: %i\n", size);
        perror("Error");
        return NULL;
    }
    if(string_init(ptr, size) < 0){
        return NULL;
    }
    return ptr;
}

void string_destroy(struct string *ptr){
    if(ptr==NULL)return;
    string_cleanup(ptr);
    free(ptr);
}

int string_resize(struct string *ptr, size_t size){
    // returns 0 on success, -1 on failure
    if(ptr==NULL)return -1;
    if(size > 0){
        if(ptr->size>0){
            ptr->data = realloc(ptr->data, size);
        }else{
            ptr->data = malloc(size);
        }
        if(ptr==NULL){
            fprintf(stderr, "Could not allocate buffer for struct string with size: %i\n", size);
            perror("Error");
            return NULL;
        }
        ptr->data[size-1] = '\0';
    }else{
        if(ptr->size>0){
            free(ptr->data);
        }
        ptr->data = empty_string;
    }
    return 0;
fail:
    ptr->size=0;
    ptr->data = empty_string;
    return -1;
}
