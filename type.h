
#ifndef _TYPE_H_
#define _TYPE_H_

typedef struct type_data Type_data;
typedef struct type Type;

struct type_data {
    const char *name;
};

struct type {
    struct type_data *data;
};



extern Type type_NULL;



void type_static_init();

#endif
