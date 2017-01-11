
// #define _GNU_SOURCE // I don't remember why I needed this.


#include <stdio.h> // getc(), EOF, FILE, size_t, perror

#include "string" // struct string
#include "lexer.h" // struct token, struct tokenlist_node, struct tokenlist, struct lexer



// Values are NOT boxed, but they are required to all be the same size. They all consist of header + body.
// Header is probably just a pointer to a "type". Body is generally a pointer to the data -- often an owned pointer,
// but it's up to the type. The type knows how to copy itself and delete itself (and WHETHER those actions are possible).
// It is required that memcpying, moving, etc a value does not invalidate its data.



struct string get_line(FILE *stream){

    // !!! UNFINISHED

    if(stream==NULL)stream = stdin;

    size_t buf_size = 8;

    struct string string;
    if(string_init(&string, buf_size) < 0){
        return string;
    }
    size_t buf_used = 0;

    char c = getc(stream);
    while(c != EOF){
        if(buf_used >= max_len){
            buf_size *= 2;
            if(string_resize(&string, buf_size) < 0){
                break;
            }
        }
        string.data[buf_used]=c;
        len++;
        string.data[buf_used]='\0';
        c = getc(stream);
    }
    return ;
}

int main(){
    struct lexer *lexer=lexer_create();

    do{
        char *line = get_line(); // somehow.
        struct tokenlist *tokenlist = lexer->lex(line);

        struct tokenlist_node *node = tokenlist->start;
        struct tokenlist_node *end = tokenlist->end;
        while(node != NULL){
            struct tokenlist_node *next = tokenlist_node_next(node, end);
            // token_print, etc
            node = next;
        }

    }while(true);

    lexer_destroy(lexer);

    printf("Program closed successfully!\n");
}


/*
int main(){
    get_c();
    do{
        char *token = NULL;
        printf("\n> ");
        get_line();
        do{
            token = parse_token();
            if(token != NULL){
                printf("\"%s\"", token);
            }
        }while(token != NULL);
    }while(true);
    printf("Program closed successfully!\n");
}
*/
