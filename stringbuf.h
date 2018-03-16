
#ifndef _STRINGBUF_H_
#define _STRINGBUF_H_

#include <stdio.h> // size_t
#include <stdbool.h> // bool

#include "type.h" // struct type


typedef struct stringbuf Stringbuf;
extern Type type_stringbuf;


struct stringbuf stringbuf_make_err();
bool stringbuf_is_err(struct stringbuf self);

struct stringbuf stringbuf_make(size_t size);
void stringbuf_unmake(struct stringbuf self);

char *stringbuf_data(struct stringbuf self);
size_t stringbuf_utf_len(struct stringbuf self);
size_t stringbuf_len(struct stringbuf self);
struct stringbuf stringbuf_buffer_resize(struct stringbuf self, size_t new_size);

#endif
