

#include <stdlib.h> // malloc, free

#include "lexer.h"

/*
    Lexers are like streams -- which are like stacks which can only pop, not push.
    We may eventually require lookahead -- probably of 1 token at most.
    Let's keep tokens as strings, and keep all whitespace tokens too.
    Perhaps we will want '\n' to be their own tokens, possibly with further whitespace before/after.

    Lexers are just functions from strings to lists of tokens.
    What kind of list? Goddamit C...
    Ah -- something like a STREAM. Right? Ok, so singly-linked.
*/


struct token {
    char *text;
    enum token_type type;
    union token_data data;
};

enum token_type {
    token_type_none,
    token_type_whitespace,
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

struct token_init(struct token *ptr, enum token_node_type type){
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
struct token_cleanup(struct token *ptr){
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


struct tokenlist_node *tokenlist_node_create(){
    struct tokenlist_node *ptr=malloc(sizeof(struct tokenlist_node));
    if(ptr==NULL)return;
    ptr->refcount=0;
    ptr->prev=NULL;
    ptr->next=NULL;
    token_init(&ptr->token);
    return ptr;
}
void tokenlist_node_destroy(struct tokenlist_node *ptr){
    if(ptr==NULL)return;
    token_cleanup(&ptr->token);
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






struct tokenlist {
    struct tokenlist *start;
    struct tokenlist *end;
};






struct lexer {
    int dummy;
};









