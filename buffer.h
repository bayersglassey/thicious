
#ifndef _BUFFER_H_
#define _BUFFER_H_

#include <stdio.h> // size_t
#include <stdbool.h> // bool

#include "type.h" // Type


typedef struct buffer_data Buffer_data;
typedef struct buffer Buffer;



struct buffer_data {
    Type type;
    size_t size; // length of the 'data' array
    char data[];
};

struct buffer {
    Buffer_data *data;
};



Buffer buffer_make_err();
bool buffer_is_err(Buffer self);

Buffer buffer_make(Type, size_t size);
void buffer_unmake(Buffer self);

Type buffer_type(Buffer self);
size_t buffer_size(Buffer self);
char *buffer_data(Buffer self);
Buffer buffer_resize(Buffer self, size_t new_size);

#endif
