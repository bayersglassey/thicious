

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


struct tokenlist_node {
    int refcount;
    struct tokenlist_node *prev;
    struct tokenlist_node *next;
    struct token token;
};


struct tokenlist {
    struct tokenlist *start;
    struct tokenlist *end;
};


struct lexer {
    int dummy;
};





