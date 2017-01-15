
/*

Right now we have empty_data, for use with special case of empty buffer.
But really, if buffer is going to be used by other types, those other types
will probably have their own definition of "empty". So empty_data will end
up not really being used (e.g. empty string still stores len=0).

Also, should buffers store type information?.. I think so.
So it's buffer_make(struct type type, size_t size)
...So we need "type.h", "type.c".

*/



#include <stdlib.h> // size_t, malloc, realloc, free
#include <stdbool.h> // true, false, bool

#include "err_print.h" // err_print_buffer
#include "buffer.h"

/*

A buffer can be in the following states:
 - undefined
 - error (self.data == NULL)
 - empty (self.data points to static memory, specifically: empty_data)
 - nonempty (self.data points to allocated memory)

*/



struct buffer_data {
    struct type type;
    size_t size;
    char data[];
}

struct buffer {
    char *data;
};



struct buffer buffer_make_err(){
    struct buffer self;
    self.data = NULL;
    return self;
}

bool buffer_is_err(struct buffer self){
    return self.data == NULL;
}

struct buffer buffer_make(struct type type, size_t size){
    const char *FUN_NAME = "buffer_make";
    struct buffer self;
    self.data = malloc(sizeof(struct buffer_data)+size);
    if(self.data == NULL){
        err_print_buffer(FUN_NAME, size);
        return self;
    }
    (size_t*)self.data = size;
    self.data += sizeof(struct buffer_data);
    return self;
}

void buffer_unmake(struct buffer self){
    if(self.data != NULL){
        free(self.data-sizeof(struct buffer_data));
    }
}


struct type buffer_type(struct buffer self){
}

size_t buffer_size(struct buffer self){
    // Returns the number of chars in the buffer -- does not include the size_t stored before it
    if(self.data == NULL || self.data == empty_data)return 0;
    return *(size_t*)(self.data - sizeof(struct buffer_data));
}

struct buffer buffer_resize(struct buffer self, size_t new_size){
    const char *FUN_NAME = "buffer_resize";
    if(new_size==0){
        buffer_unmake(self);
        self.data = empty_data;
    }else{
        char *data = NULL;
        if(self.data == NULL || self.data == empty_data){
            data = malloc(sizeof(size_t)+new_size);
        }else{
            data = realloc(self.data-sizeof(size_t), sizeof(size_t)+new_size);
        }
        if(data==NULL){
            err_print_buffer(FUN_NAME, new_size);
            buffer_unmake(self);
            self.data = NULL;
            return self;
        }
        (size_t*)data = new_size;
        data += sizeof(size_t);
        self.data = data;
    }
    return self;
}
