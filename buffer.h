
#ifndef _BUFFER_H_
#define _BUFFER_H_

#include <stdio.h> // size_t
#include <stdbool.h> // true, false, bool

#include "type.h" // struct type


struct buffer;


struct buffer buffer_make_err();
bool buffer_is_err(struct buffer self);

struct buffer buffer_make(struct type type, size_t size);
void buffer_unmake(struct buffer self);

struct type buffer_type();
size_t buffer_size(struct buffer self);
struct buffer buffer_resize(struct buffer self, size_t new_size);

#endif
