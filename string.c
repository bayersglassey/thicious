

/*
    Primary export: struct string
    Wraps a '\0'-terminated string stored in a char* buffer.
    The buffer is guaranteed not to be a NULL pointer, so that it's always safe to use
    with strlen, printf, etc which expect non-NULL pointers to '\0'-terminated strings.
*/


#include <stdlib.h> // size_t, malloc, realloc, free
#include <stdbool.h> // true, false, bool

#include "err_print.h"
#include "string.h"



const char *empty_string = "";

struct string {

    // buf: Pointer to '\0'-terminated string -- either we own it, or it points to empty_string, or it's NULL if we want to indicate an error.
    // If we own the buffer, then *(size_t*)(buf - sizeof(size_t)) is the size of the buffer (not including the size_t itself).
    // If we're representing an error, then len is 0 and buf is NULL.
    char *buf;

    // len: length of the string
    size_t len;

};

struct string string_err(){
    struct string self;
    self.buf = NULL;
    self.len = 0;
    return self;
}

bool string_is_err(struct string self){
    return self.buf == NULL;
}

struct string string_make(size_t size){
    const char *FUN_NAME = "string_make";
    struct string self;
    if(string_init(&self, size) < 0){
        err_print_chain(FUN_NAME);
        return string_err();
    }
    return self;
}

void string_unmake(struct string self){
    string_cleanup(&self);
}

int string_init(struct string *ptr, size_t size){
    // returns 0 on success, -1 on failure
    const char *FUN_NAME = "string_init";
    if(ptr==NULL){
        err_print_NULL(FUN_NAME, "struct string");
        return -1;
    }
    if(size>1){
        ptr->buf = malloc(sizeof(size_t)+size);
        if(ptr->buf == NULL){
            err_print_buffer(FUN_NAME, size);
            goto fail;
        }
        (size_t*)ptr->buf = size;
        ptr->buf += sizeof(size_t);
        ptr->buf[0] = '\0';
    }else{
        ptr->buf = empty_string;
    }
    ptr->len = 0;
    return 0;
fail:
    ptr->buf = empty_string;
    ptr->len = 0;
    return -1;
}

void string_cleanup(struct string *ptr){
    if(ptr==NULL)return;
    if(ptr->buf != empty_string)free(ptr->buf - sizeof(size_t));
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
        err_print_chain(FUN_NAME);
        return NULL;
    }
    return ptr;
}

void string_destroy(struct string *ptr){
    string_cleanup(ptr);
    free(ptr);
}



size_t string_buf_size(struct string *ptr){
    // Returns the number of chars in the buffer -- does not include the size_t stored before it
    if(ptr==NULL)return 0;
    if(ptr->buf == empty_string)return 1;
    return *(size_t*)(ptr->buf - sizeof(size_t));
}

int string_buf_resize(struct string *ptr, size_t new_size){
    // returns 0 on success, -1 on failure
    const char *FUN_NAME = "string_buf_resize";
    if(ptr==NULL){
        err_print_NULL(FUN_NAME, "struct string");
        return -1;
    }
    size_t min_size = ptr->len + 1;
    if(new_size < min_size){
        new_size = min_size;
    }
    if(size > 1){
        if(ptr->buf != empty_string){
            ptr->buf = realloc(ptr->buf - sizeof(size_t), new_size);
        }else{
            ptr->buf = malloc(new_size);
        }
        if(ptr->buf==NULL){
            err_print_buffer(FUN_NAME, new_size);
            return -1;
        }
        (size_t*)ptr->buf = new_size;
        ptr->buf += sizeof(size_t);
    }else{
        if(ptr->buf != empty_string){
            free(ptr->buf - sizeof(size_t));
            ptr->buf = empty_string;
        }
    }
    return 0;
}
