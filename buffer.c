

#include <stdlib.h> // size_t, malloc, realloc, free
#include <stdbool.h> // true, false, bool

#include "err_print.h" // err_print_...
#include "type.h" // struct type, type_NULL

#include "buffer.h"



struct buffer buffer_make_err(){
    struct buffer self = {
        .data = NULL
    };
    return self;
}

bool buffer_is_err(struct buffer self){
    return self.data == NULL;
}

struct buffer buffer_make(struct type type, size_t size){
    struct buffer self;
    self.data = malloc(sizeof(struct buffer_data)+size);
    if(self.data == NULL){
        err_print_buffer(__func__, size);
        return self;
    }
    self.data->size = size;
    self.data->type = type;
    return self;
}

void buffer_unmake(struct buffer self){
    free(self.data);
}



struct type buffer_type(struct buffer self){
    if(self.data == NULL)return type_NULL;
    return self.data->type;
}

size_t buffer_size(struct buffer self){
    if(self.data == NULL)return 0;
    return self.data->size;
}

char *buffer_data(struct buffer self){
    if(self.data == NULL)return NULL;
    return self.data->data;
}

struct buffer buffer_resize(struct buffer self, size_t new_size){
    char *data = NULL;
    if(self.data == NULL){
        err_print_NULL(__func__, "struct buffer");
        return buffer_make_err();
    }else{
        self.data = realloc(self.data, sizeof(struct buffer_data)+new_size);
    }
    if(self.data==NULL){
        // If the realloc fails, DON'T free the old memory.
        // Just like with realloc itself, caller should have held on to the
        // old struct buffer in case buffer_resize fails.
        err_print_buffer(__func__, new_size);
        return self;
    }
    self.data->size = new_size;
    return self;
}
