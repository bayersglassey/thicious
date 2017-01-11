

/*
    Primary export: struct string
    Wraps a '\0'-terminated string.
    The struct string knows the size of the char* buffer, and the end of the string (location of the '\0').
    The buffer is guaranteed not to be a NULL pointer, so that it's always safe to use
    with strlen, printf, etc which expect non-NULL pointers to '\0'-terminated strings.
*/


#include <stdlib.h> // size_t, malloc, realloc, free
#include <stdio.h> // perror, fprintf, stderr

#include "string.h"


//
// ERROR-PRINTING FUNCTIONS:
//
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
void err_print_neg_len(const char *FUN_NAME, size_t len){
    fprintf(stderr, "%s: Was passed negative length: %i\n", FUN_NAME, len);
}




const char *empty_string = "";

struct string {
    size_t size; // size of data buffer
    char *data; // '\0'-terminated string -- either we own it, or it points to empty_string
    char *data_end; // location of terminating '\0' in data buffer
};

int string_init(struct string *ptr, size_t len){
    // returns 0 on success, -1 on failure
    const char *FUN_NAME = "string_init";
    if(ptr==NULL){
        err_print_NULL(FUN_NAME, "struct string");
        return -1;
    }
    if(len<0){
        err_print_neg_len(FUN_NAME, len);
        goto fail;
    }
    size_t size = len+1;
    ptr->size=size;
    if(size>1){
        ptr->data = malloc(size);
        if(ptr->data == NULL){
            err_print_buffer(FUN_NAME, size);
            goto fail;
        }
        ptr->data[0] = '\0';
    }else{
        ptr->data = empty_string;
    }
    ptr->data_end = ptr->data;
    return 0;
fail:
    ptr->size=1;
    ptr->data = empty_string;
    ptr->data_end = ptr->data;
    return -1;
}

void string_cleanup(struct string *ptr){
    if(ptr==NULL)return;
    if(ptr->data != empty_string)free(ptr->data);
}

struct string *string_create(size_t size){
    // returns pointer on success, NULL on failure
    const char *FUN_NAME = "string_create";
    struct string *ptr = malloc(sizeof(struct string));
    if(ptr==NULL){
        err_print_alloc(FUN_NAME, "struct string");
        return NULL;
    }
    if(string_init(ptr, size) < 0){
        return NULL;
    }
    return ptr;
}

void string_destroy(struct string *ptr){
    string_cleanup(ptr);
    free(ptr);
}



size_t string_len(struct string *ptr){
    if(ptr==NULL)return 0;
    return ptr->data_end - ptr->data;
}

int string_set_len_limit(struct string *ptr, size_t len){
    // returns 0 on success, -1 on failure
    const char *FUN_NAME = "string_set_len_limit";
    if(ptr==NULL){
        err_print_NULL(FUN_NAME, "struct string");
        return -1;
    }
    if(len<0){
        err_print_neg_len(FUN_NAME, len);
        return -1;
    }
    size_t size = len+1;
    if(size < ptr->size){
        size = ptr->size;
    }
    if(size > 1){
        if(ptr->data != empty_string){
            ptr->data = realloc(ptr->data, size);
        }else{
            ptr->data = malloc(size);
        }
        if(ptr==NULL){
            err_print_buffer(FUN_NAME, size);
            return NULL;
        }
    }else{
        if(ptr->data != empty_string){
            free(ptr->data);
        }
        ptr->data = empty_string;
        ptr->data_end = ptr->data;
    }
    return 0;
}
