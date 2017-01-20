
#ifndef _ERR_PRINT_H_
#define _ERR_PRINT_H_

void err_print_NULL(const char *FUN_NAME, const char *type_name);
void err_print_buffer(const char *FUN_NAME, size_t size);
void err_print_alloc(const char *FUN_NAME, const char *type_name);
void err_print_chain(const char *FUN_NAME);

#endif
