
#ifndef _TYPE_H_
#define _TYPE_H_

struct type_data;
struct type;

extern const struct type type_NULL;



struct type_data {
    const char *name;
};

struct type {
    struct type_data *data;
};


#endif
