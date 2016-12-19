



struct itemtype;
struct item;
struct stack;
struct word;
typedef void stack_action(struct stack *);



typedef struct item *(item_copy)(struct item *);
typedef void (item_delete)(struct item *);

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
    bool is_volatile
){
    struct itemtype *itemtype = malloc(sizeof(struct itemtype));
    itemtype->name = strclone(name);
    itemtype->is_copyable = is_copyable;
    itemtype->is_deletable = is_deletable;
    itemtype->is_volatile = is_volatile;
    return itemtype;
}





