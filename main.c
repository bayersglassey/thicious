
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define true 1
#define false 0



// Values are NOT boxed, but they are required to all be the same size. They all consist of header + body.
// Header is probably just a pointer to a "type". Body is generally a pointer to the data -- often an owned pointer,
// but it's up to the type. The type knows how to copy itself and delete itself (and WHETHER those actions are possible).
// It is required that memcpying, moving, etc a value does not invalidate its data.



char *strclone(const char *s, int len = -1){
    if(len<0)len = strlen(s);
    char *new_s = malloc(sizeof(char) * (len + 1));
    memcpy(new_s, s, sizeof(char) * len);
    new_s[len] = '\0';
    return new_s;
}



struct itemtype {
    char *name;
    int is_copyable;
    int is_deletable;
};

struct itemtype *new_itemtype(const char *name, int is_copyable, int is_deletable){
    struct itemtype *itemtype = malloc(sizeof(struct itemtype));
    itemtype->name = strclone(name);
    itemtype->is_copyable = is_copyable;
    itemtype->is_deletable = is_deletable;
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




struct itemtype *itemtype_int = new_itemtype("int", true, true);

void init_item_int(struct item *item, int i){
    item->type = itemtype_int;
    item->data.i = i;
}




#define MAX_TOKEN_LEN 20

char prev_c='\0';
char cur_c='\0';

void get_c(){
    prev_c = cur_c;
    int c = getchar();
    if(c == EOF)c = '\0';
    cur_c = c;
    // printf("[%c]", cur_c);
}

void eat_whitespace(){
    while(isspace(cur_c) && cur_c != '\0'){
        get_c();
    }
}

char *parse_token(){
    char buf[MAX_TOKEN_LEN];
    int len=0;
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
    token = strclone(buf, len);
    printf(" \"%s\" ", token);
    return token;
}




int main(){
    get_c();
    char* token=NULL;
    do{
        token = parse_token();
        printf("\n> ");
    }while(token != NULL && strcmp(token, "bye") != 0);
    printf("Program closed successfully!\n");
}
