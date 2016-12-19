
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

typedef int bool;
#define true 1
#define false 0



// Values are NOT boxed, but they are required to all be the same size. They all consist of header + body.
// Header is probably just a pointer to a "type". Body is generally a pointer to the data -- often an owned pointer,
// but it's up to the type. The type knows how to copy itself and delete itself (and WHETHER those actions are possible).
// It is required that memcpying, moving, etc a value does not invalidate its data.






struct item_type *item_type_null = NULL;
struct item_type *item_type_int = NULL;

void init_item_types(){
    item_type_int = new_item_type("int",  true,  true, false);
    item_type_int = new_item_type("int",  true,  true, false);
}



void init_item_int(struct item *item, int i){
    // item->type = itemtype_int;
    item->data.i = i;
}




struct word {
    char *name;
    stack_action *action;
};




#define MAX_TOKEN_LEN 20

char *c_buf = NULL;
size_t c_buf_len = 0;
int c_buf_i = 0;

char prev_c='\0';
char cur_c='\0';

void get_c(){
    prev_c = cur_c;
    if(c_buf_i < c_buf_len){
        cur_c = c_buf[c_buf_i];
        c_buf_i++;
    }else{
        cur_c = '\0';
    }
    printf("[%c]", cur_c);
}

void get_line(){
    if(c_buf != NULL)free(c_buf);
    getline(&c_buf, &c_buf_len, stdin);
}

/*
void get_c(){
    prev_c = cur_c;
    int c = getchar();
    if(c == EOF)c = '\0';
    cur_c = c;
    // printf("[%c]", cur_c);
}
*/

void eat_whitespace(){
    while(isspace(cur_c) && cur_c != '\0'){
        get_c();
    }
}

char *parse_token(){
    char buf[MAX_TOKEN_LEN];
    size_t len=0;
    eat_whitespace();
    while(len < MAX_TOKEN_LEN && !isspace(cur_c)){
        // printf("<%c>", cur_c);
        buf[len] = cur_c;
        len += 1;
        get_c();
    }
    if(len==0)return NULL;
    while(!isspace(cur_c)){
        printf("<!%c!>", cur_c);
        get_c();
    }
    char *token = strclonen(buf, len);
    return token;
}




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
