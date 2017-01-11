
#ifndef _STRING_H_
#define _STRING_H_

#include <stdio.h> // size_t

struct string;


int string_init(struct string *ptr, size_t size);
void string_cleanup(struct string *ptr);
struct string *string_create(size_t size);
void string_destroy(struct string *ptr);

size_t string_len(struct string *ptr);
int string_set_len_limit(struct string *ptr, size_t len);

#endif
