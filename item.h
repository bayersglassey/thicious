
struct itemtype;

struct item;

typedef struct item *(item_copy)(struct item *);
typedef void (item_delete)(struct item *);

struct stack;

typedef void stack_action(struct stack *);

struct word;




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

void init_item_null(struct item *item){
    item->type = NULL;
    item->data.i = 0;
}

struct stack {
    struct stack *prev;
    int prev_overlap;
    int len;
    struct item items[];
};

struct stack *new_stack(struct stack *prev, int prev_overlap, int len){
    struct stack *stack = malloc(sizeof(struct stack) + sizeof(struct item) * len);
    stack->prev = prev;
    stack->prev_overlap = prev_overlap;
    stack->len = len;
    {
        //int i=0;
        for(int i=0; i<len; i++){
            //init_item_null(stack->items[i]);
        }
    }
    return stack;
}




