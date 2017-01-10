

#include <stdio.h> // perror
#include <stdlib.h> // malloc, free

#include "lexer.h"

/*
    Lexers store some state, like the symbol table, row, col, tabs, and whether this line will be code, comment, or string.
    Lexers take strings and return tokenlists.
*/


struct token {
    char *text;
    enum token_type type;
    union token_data data;
};

enum token_type {
    token_type_none,
    token_type_whitespace,
    token_type_newline,
    token_type_number,
    token_type_name,
    token_type_op,
    token_type_tokenlist,
    token_type_string,
    token_types
};

union token_data {
    int number;
    char *string;
    struct tokenlist *tokenlist;
};

void token_init(struct token *ptr, enum token_node_type type){
    if(ptr==NULL)return;
    ptr->text=NULL;
    ptr->type=type;
    switch(ptr->type){
        case token_type_number:
            ptr->data.number = 0; break;
        case token_type_tokenlist:
            ptr->data.tokenlist = NULL; break;
        case token_type_string:
            ptr->data.string = NULL; break;
        default: break;
    }
}
void token_cleanup(struct token *ptr){
    if(ptr==NULL)return;
    free(ptr->text);
    switch(ptr->type){
        case token_type_tokenlist:
            tokenlist_destroy(ptr->data.tokenlist); break;
        case token_type_string:
            free(ptr->data.string); break;
        default: break;
    }
}




struct tokenlist_node {
    int refcount;
    struct tokenlist_node *prev;
    struct tokenlist_node *next;
    struct token token;
};


struct tokenlist_node *tokenlist_node_create(enum token_type type){
    struct tokenlist_node *ptr=malloc(sizeof(struct tokenlist_node));
    if(ptr==NULL){
        perror("Could not allocate struct tokenlist_node");
        return;
    }
    ptr->refcount=0;
    ptr->prev=NULL;
    ptr->next=NULL;
    token_init(&ptr->token, type);
    return ptr;
}
void tokenlist_node_destroy(struct tokenlist_node *ptr){
    if(ptr==NULL)return;
    token_cleanup(&ptr->token);
    if(ptr->prev!=NULL)ptr->prev->next=NULL;
    if(ptr->next!=NULL)ptr->next->prev=NULL;
    free(ptr);
}
void tokenlist_node_attach(struct tokenlist_node *ptr){
    if(ptr==NULL)return;
    ptr->refcount++;
}
void tokenlist_node_detach(struct tokenlist_node *ptr){
    if(ptr==NULL)return;
    ptr->refcount--;
    if(ptr->refcount <= 0){
        tokenlist_node_destroy(ptr);
    }
}
struct tokenlist_node *tokenlist_node_next(struct tokenlist_node *node, struct tokenlist_node *end){
    return node==end? NULL : node->next;
}





struct tokenlist {
    /*
        If start is NULL, end should be NULL also.
        Otherwise, they should be the start and end of a doubly-linked list.
        This list can be a slice of a longer list -- that is,
        start->prev and end->next can be non-NULL.
        In that case pushing to the list no longer makes sense, and throws an error.
        How do we thow/catch errors in C?..
    */
    struct tokenlist_node *start;
    struct tokenlist_node *end;
};

struct tokenlist *tokenlist_create(struct tokenlist_node *start, struct tokenlist_node *end){
    struct tokenlist *ptr = malloc(sizeof(struct tokenlist));
    if(ptr==NULL){
        perror("Could not allocate struct tokenlist");
        return;
    }
    prt->start = start;
    prt->end = end;
    struct tokenlist_node *node = start;
    while(node != NULL){
        struct tokenlist_node *next = tokenlist_node_next(node, end);
        tokenlist_node_attach(node);
        node = next;
    }
    return ptr;
}
void tokenlist_destroy(struct tokenlist *ptr){
    if(ptr==NULL)return;
    struct tokenlist_node *node = ptr->start;
    struct tokenlist_node *end = ptr->end;
    while(node != NULL){
        struct tokenlist_node *next = tokenlist_node_next(node, end);
        tokenlist_node_detach(node);
        node = next;
    }
    free(ptr);
}
struct tokenlist *tokenlist_copy(struct tokenlist *ptr){
    if(ptr==NULL)return NULL;
    return tokenlist_create(ptr->start, ptr->end);
}
void tokenlist_pop(struct tokenlist *ptr){
    if(ptr==NULL)return;
    if(ptr->start == NULL)return;
    tokenlist_node_detach(ptr->start);
    if(ptr->start == ptr->end){
        ptr->start = NULL;
        ptr->end = NULL;
    }else{
        ptr->start = ptr->start->next;
    }
}
struct token *tokenlist_peek(struct tokenlist *ptr, int n){
    if(ptr==NULL)return NULL;
    struct tokenlist_node *node = ptr->start;
    struct tokenlist_node *end = ptr->end;
    while(n>0 && node != NULL){
        struct tokenlist_node *next = tokenlist_node_next(node, end);
        node = next;
        n--;
    }
    if(node==NULL)return NULL;
    return &node->token;
}







struct lexer {
    struct tokenlist *lhs;
};









