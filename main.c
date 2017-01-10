
// #define _GNU_SOURCE // I don't remember why I needed this.


#include <stdio.h> // getc(), EOF, FILE, size_t, perror

#include "lexer.h" // struct token, struct tokenlist_node, struct tokenlist, struct lexer



// Values are NOT boxed, but they are required to all be the same size. They all consist of header + body.
// Header is probably just a pointer to a "type". Body is generally a pointer to the data -- often an owned pointer,
// but it's up to the type. The type knows how to copy itself and delete itself (and WHETHER those actions are possible).
// It is required that memcpying, moving, etc a value does not invalidate its data.


struct string {
    size_t size;
    char *data;
};

int string_init(struct string *ptr, size_t size){
    // returns 0 on success, -1 on failure
    if(ptr==NULL)return;
    ptr->size=size;
    if(size>0){
        ptr->data = malloc(size);
        if(ptr->data == NULL){
            perror("Could not allocate struct tokenlist_node");
            str->size=0;
            return -1;
        }
        ptr->data[0] = '0';
    }
    return 0;
}

void string_cleanup(struct string *ptr){
    if(ptr==NULL)return;
    if(ptr->size>0)free(ptr->data);
}

struct string *string_create(size_t size){
    // returns pointer on success, NULL on failure
    char *ptr = malloc(sizeof(struct string));
    ptr[0] = '0';
    return ptr;
}

void string_destroy(struct string *ptr){
    if(ptr==NULL)return;
    string_cleanup(ptr);
    free(ptr);
}



char *get_line(FILE *stream){
    size_t buf_size = 8;
    char *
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
