
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "str.h"
#include "item.h"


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
){
    struct itemtype *itemtype = malloc(sizeof(struct itemtype));
    itemtype->name = strclone(name);
    itemtype->is_copyable = is_copyable;
    itemtype->is_deletable = is_deletable;
    itemtype->is_volatile = is_volatile;
    itemtype->copy = copy;
    itemtype->delete = delete;
    return itemtype;
}



void item_copy_memmove(struct item *item_to, struct item *item_from){
    memmove(item_from, item_to, sizeof(struct item));
}

void item_delete_noop(struct item *item){
}



struct itemtype *itemtype_null;
struct itemtype *itemtype_int;

void init_itemtypes(){
    struct itemtype *itemtype_null = new_itemtype("null"      ,  true,  true, false, &item_copy_memmove  , &item_delete_noop);
    struct itemtype *itemtype_int  = new_itemtype("int"       ,  true,  true, false, &item_copy_memmove  , &item_delete_noop);
}



void init_item_null(struct item *item){
    item->type = NULL;
    item->data.i = 0;
}

void init_item_int(struct item *item, int i){
    item->type = itemtype_int;
    item->data.i = i;
}



