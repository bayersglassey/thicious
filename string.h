
#ifndef _STRING_H_
#define _STRING_H_

#include <stdio.h> // size_t
#include <stdbool.h> // true, false, bool

struct string;


struct string string_err();
bool string_is_err(struct string self);

struct string string_make(size_t size);
void string_unmake(struct string self);
int string_init(struct string *ptr, size_t size);
void string_cleanup(struct string *ptr);
struct string *string_create(size_t size);
void string_destroy(struct string *ptr);

size_t string_buf_size(struct string *ptr);
int string_buf_resize(struct string *ptr, size_t new_size);

#endif
