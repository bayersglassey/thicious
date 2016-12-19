

#ifndef _ITEM_H_
#define _ITEM_H_

struct itemtype;

struct item;

typedef struct item *(item_copy)(struct item *item_to, struct item *item_from);
typedef void (item_delete)(struct item *item);



struct itemtype {
    char *name; // owned, non-NULL, '\0'-terminated
    bool is_copyable;
    bool is_deletable;
    bool is_volatile;
    item_copy *copy;
    item_delete *delete;
};

struct itemtype *new_itemtype(
    const char *name,
    bool is_copyable,
    bool is_deletable,
    bool is_volatile,
    item_copy *copy,
    item_delete *delete
);

void init_itemtypes();




struct item {
    struct itemtype *type;
    union {
        struct item *item_ptr;
        char c;
        char *c_ptr;
        int i;
        int *i_ptr;
        void *p;
    } data;
};




struct itemtype *itemtype_null = NULL;
void init_item_null(struct item *item);

struct itemtype *itemtype_int = NULL;
void init_item_int(struct item *item, int i);





#endif
