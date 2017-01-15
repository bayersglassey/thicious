
// #define _GNU_SOURCE // I don't remember why I needed this.


#include <stdio.h> // getc(), EOF, FILE, size_t, perror

#include "err_print.h" // err_print_NULL
#include "string" // struct string
#include "lexer.h" // struct token, struct tokenlist_node, struct tokenlist, struct lexer



// Crap, I've been sucked into overdesigning things again. Strings, specifically.
// I'm moving towards a struct string like:
/*
    struct string {
        size_t len; // keeps track of terminating '\0'
        size_t buf_size; // not necessary, but probably a good idea
        char buf[];
    };
*/
// ...and then always passing around pointers to these, with NULL being an error value (of course).
// A similar design can be used for basically every type... OK BUT BUT:
//
// *** BUT, I want certain simple types to be usable directly, not via pointers!
// Strings should be one of those things. Integers another.
// Basically I want to be able to have one int and one pointer be the basic structure of everything.
// Small values should fit directly into the int, with the pointer being NULL (or point to some static value).
// Larger values will store malloced stuff in the pointer.
//
// So: all types' sizes should be 2*max(sizeof(int), sizeof(void*), sizeof(void(*)())) ...or something.
//
// What about type info?..
// The pointer should never be NULL. Its first member for all types should be pointer to the type.
// Each type should define a global value of itself for error, and (at least) one for 'only need to use the int, not the pointer'.
//
// For struct string, the int should basically not be used... since we would never want to modify it without modifying the buffer too.
// OR IN FACT: I should be using it for single letters!.. so let's do UTF-8. All codepoints fit in 64 bits.







// Values are NOT boxed, but they are required to all be the same size. They all consist of header + body.
// Header is probably just a pointer to a "type". Body is generally a pointer to the data -- often an owned pointer,
// but it's up to the type. The type knows how to copy itself and delete itself (and WHETHER those actions are possible).
// It is required that memcpying, moving, etc a value does not invalidate its data.


// In C, if we want to be able to pass values around freely, every type should have one value which represents 'error'.
// So when we design our own types, we should decide what their error values are.


struct string get_line(FILE *stream){
    // returns NULL on error
    const char *FUN_NAME = "get_line";

    if(stream==NULL){
        err_print_NULL(FUN_NAME, "FILE");
        return string_err();
    }

    const size_t max_buf_incr = 1024;
    size_t buf_size = 8;
    size_t buf_used = 0;

    struct string string = string_make(buf_size);
    if(string_is_err(string)){
        err_print_chain(FUN_NAME);
        return string;
    }

    char c = getc(stream);
    while(c != EOF){
        if(buf_used >= buf_size){

            size_t buf_incr = buf_size;
            if(buf_incr > max_buf_incr)buf_incr = max_buf_incr;

            buf_size += buf_incr;

            if(string_resize(&string, buf_size) < 0){
                err_print_chain(FUN_NAME);
                return string_to_err(string);
            }
        }
        string.buf[buf_used]=c;
        buf_used++;
        c = getc(stream);
    }
    string.buf[buf_used]='\0';
    return string;
}

int main(){
    struct lexer *lexer=lexer_create();

    do{
        struct string line = get_line();

        struct tokenlist *tokenlist = lexer->lex(line->buf);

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
