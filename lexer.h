

#ifndef _LEXER_H_
#define _LEXER_H_


struct token;
enum token_type;
union token_data;

struct tokenlist_node;
struct tokenlist;

struct lexer;




void token_init(struct token *ptr);
void token_cleanup(struct token *ptr);

struct tokenlist_node *tokenlist_node_create();
void tokenlist_node_destroy(struct tokenlist_node *ptr);
void tokenlist_node_attach(struct tokenlist_node *ptr);
void tokenlist_node_detach(struct tokenlist_node *ptr);
struct tokenlist_node *tokenlist_node_next(struct tokenlist_node *node, struct tokenlist_node *end);

struct tokenlist *tokenlist_create(struct tokenlist_node *start, struct tokenlist_node *end);
void tokenlist_destroy(struct tokenlist *ptr);
struct tokenlist *tokenlist_copy(struct tokenlist *tokenlist);
void tokenlist_push(struct tokenlist *tokenlist, enum token_type type);
void tokenlist_pop(struct tokenlist *tokenlist);
struct token *tokenlist_peek(struct tokenlist *tokenlist, int n);

struct lexer *lexer_create();
void lexer_destroy(struct lexer *ptr);
struct tokenlist *lexer_lex(struct lexer *lexer, const char *text);


#endif
