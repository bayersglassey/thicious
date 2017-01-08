

#ifndef _ITEM_H_
#define _ITEM_H_

//#include "str.h"


struct itemtype;

union itemdata;
struct item;



union item_data {
    struct item *item_ptr;
    char c;
    char *c_ptr;
    int i;
    int *i_ptr;
    void *p;
};

struct item {
    int i;
    struct itemtype *type;
    union item_data data;
};



typedef void (item_copy)(struct item *item_to, struct item *item_from);
typedef void (item_delete)(struct item *item);



struct itemtype *new_itemtype(
    const char *name,
    bool is_copyable,
    bool is_deletable,
    bool is_volatile,
    item_copy *copy,
    item_delete *delete
);

void init_itemtypes();



item_copy item_copy_memcpy;
item_delete item_delete_noop;


extern struct itemtype *itemtype_null;
extern struct itemtype *itemtype_int;
void init_item_null(struct item *item);
void init_item_int(struct item *item, int i);





#endif
