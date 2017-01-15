
#ifndef _STRING_H_
#define _STRING_H_

#include <stdio.h> // size_t
#include <stdbool.h> // true, false, bool


struct string;


struct string string_make_err();
bool string_is_err(struct string self);

struct string string_make(size_t size);
void string_unmake(struct string self);

char *string_data(struct string self);
size_t string_len(struct string self);
struct string string_buf_resize(struct string self, size_t new_size);

#endif
