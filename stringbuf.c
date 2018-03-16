

/*
    Primary export: struct stringbuf
    Wraps a '\0'-terminated UTF-8 string.

    Codepoints are different from stringbufs of length 1, and should be a different type. (strings of length 1, perhaps?..)
    Codepoints will be stored as wide chars or whatever (the x in U+x).

    We can't return pointers to self since we're passing copies around!
    So the only special stringbuffer should be the empty one, containing "" with a buffer length of 1.
    That's the default value; as soon as you increase the buffer size from 1, it has to be allocated.


    *** Having struct type contain struct type_data results in my struct type values not being considered constants.
    *** I want to use the pointers directly, after all.

    First of all: let's move to using typedefs. Type, Buffer, etc.
    Second of all: I guess we can't have struct literals in static initializers. Goddamit.
        Anyway, that means we need a "static initialization" function for each type.
        type_static_init() ?.. ya!

*/


#include <stdlib.h> // size_t, malloc, realloc, free
#include <stdbool.h> // true, false, bool

#include "err_print.h" // err_print_...
#include "buffer.h" // struct buffer, struct buffer_data, buffer_...
#include "type.h" // struct type, type_NULL

#include "stringbuf.h"



struct type_data *type_data_stringbuf = &(struct type_data){
    .name = "stringbuf"
};






struct stringbuf_data {
    size_t utf_len; // length of the string (in UTF-8 codepoints, including terminating '\0' if present)
    size_t len; // length of the string (in chars)
    char data[];
};

struct stringbuf {
    struct buffer buffer; // should have a struct stringbuf_data as its data
};




struct buffer_data *buffer_data_stringbuf_err = &(struct buffer_data){
    .type.data = type_data_stringbuf,
    .size = 0
};

struct buffer_data *buffer_data_stringbuf_empty = &(struct buffer_data){
    .type = (const struct type){
        .data = type_data_stringbuf
    },
    .size = 1,
    .data = ""
};



struct stringbuf stringbuf_make_err(){
    struct stringbuf self = {
        .buffer = {
            .data = buffer_data_stringbuf_err
        }
    };
    return self;
}

bool stringbuf_is_err(struct stringbuf self){
    return buffer_is_err(self.buffer) || self.buffer.data == buffer_data_stringbuf_err;
}


struct stringbuf stringbuf_make(size_t size){
    struct stringbuf self;
    if(size == 0){
    }else if(size == 1){
        self.buffer.data = buffer_data_stringbuf_empty;
    }else{
        self.buffer = buffer_make(type_stringbuf, sizeof(struct stringbuf_data) + size);
        if(buffer_is_err(self.buffer)){
            err_print_chain(__func__);
            self.buffer.data = buffer_data_stringbuf_err;
            return self;
        }
        self.buffer.len = 0;
        self.buffer.utf_len = 0;
    }
    return self;
}

void stringbuf_unmake(struct stringbuf self){
    if(self.buffer.data != NULL && self.buffer.data != buffer_data_stringbuf_err && self.buffer.data != buffer_data_stringbuf_empty){
        buffer_unmake(self.buffer);
    }
}


struct stringbuf_data *stringbuf_stringbuf_data(struct stringbuf self){
    # UNSAFE! Only for internal use, though.
    return (struct stringbuf_data*)self.buffer.data;
}


char *stringbuf_data(struct stringbuf self){
    if(self.buffer.data == NULL){
    }
    if(self.buffer.data == buffer_data_stringbuf_err){
    }
    if(self.buffer.data == buffer_data_stringbuf_unbuffered){
        return self.unbuffered_data;
    }else{
        return ((struct stringbuf_data*)self.buffer.data)->data;
    }
}

size_t stringbuf_utf_len(struct stringbuf self){
}

size_t stringbuf_len(struct stringbuf self){
}

struct stringbuf stringbuf_buffer_resize(struct stringbuf self, size_t new_size){
}






struct stringbuf stringbuf_make(size_t size){
    struct stringbuf self;
    return self;
}

void stringbuf_unmake(struct stringbuf self){
    stringbuf_cleanup(&self);
}

int stringbuf_init(struct stringbuf *ptr, size_t size){
    // returns 0 on success, -1 on failure
    if(ptr==NULL){
        err_print_NULL(__func__, "struct stringbuf");
        return -1;
    }
    if(size>1){
        ptr->buf = malloc(sizeof(size_t)+size);
        if(ptr->buf == NULL){
            err_print_buffer(__func__, size);
            goto fail;
        }
        (size_t*)ptr->buf = size;
        ptr->buf += sizeof(size_t);
        ptr->buf[0] = '\0';
    }else{
        ptr->buf = empty_stringbuf;
    }
    ptr->len = 0;
    return 0;
fail:
    ptr->buf = empty_stringbuf;
    ptr->len = 0;
    return -1;
}

void stringbuf_cleanup(struct stringbuf *ptr){
    if(ptr==NULL)return;
    if(ptr->buf != empty_stringbuf)free(ptr->buf - sizeof(size_t));
}

struct stringbuf *stringbuf_create(size_t size){
    // returns pointer on success, NULL on failure
    struct stringbuf *ptr = malloc(sizeof(struct stringbuf));
    if(ptr==NULL){
        err_print_alloc(__func__, "struct stringbuf");
        return NULL;
    }
    if(stringbuf_init(ptr, size) < 0){
        err_print_chain(__func__);
        return NULL;
    }
    return ptr;
}

void stringbuf_destroy(struct stringbuf *ptr){
    stringbuf_cleanup(ptr);
    free(ptr);
}



size_t stringbuf_buf_size(struct stringbuf *ptr){
    // Returns the number of chars in the buffer -- does not include the size_t stored before it
    if(ptr==NULL)return 0;
    if(ptr->buf == empty_stringbuf)return 1;
    return *(size_t*)(ptr->buf - sizeof(size_t));
}

int stringbuf_buf_resize(struct stringbuf *ptr, size_t new_size){
    // returns 0 on success, -1 on failure
    if(ptr==NULL){
        err_print_NULL(__func__, "struct stringbuf");
        return -1;
    }
    size_t min_size = ptr->len + 1;
    if(new_size < min_size){
        new_size = min_size;
    }
    if(size > 1){
        if(ptr->buf != empty_stringbuf){
            ptr->buf = realloc(ptr->buf - sizeof(size_t), new_size);
        }else{
            ptr->buf = malloc(new_size);
        }
        if(ptr->buf==NULL){
            err_print_buffer(__func__, new_size);
            return -1;
        }
        (size_t*)ptr->buf = new_size;
        ptr->buf += sizeof(size_t);
    }else{
        if(ptr->buf != empty_stringbuf){
            free(ptr->buf - sizeof(size_t));
            ptr->buf = empty_stringbuf;
        }
    }
    return 0;
}
