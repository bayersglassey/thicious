
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN_LEN 20

char cur_c='\0';
char next_c='\0';
char prev_c='\0';

void get_c(){
    prev_c = cur_c;
    cur_c = next_c;
    int c = getchar();
    if(c == EOF)c = '\0';
    next_c = c;
    printf("[%c]", cur_c);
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
        printf("<%c>", cur_c);
        buf[len] = cur_c;
        len += 1;
        get_c();
    }
    if(len==0)return NULL;
    while(!isspace(cur_c)){
        printf("<!%c!>", cur_c);
        get_c();
    }
    char *token = malloc(sizeof(char) * (len + 1));
    memcpy(token, buf, sizeof(char) * len);
    token[len] = '\0';
    printf(" \"%s\" ", token);
    return token;
}

int main(){
    get_c();
    get_c();
    char* token=NULL;
    do{
        token = parse_token();
    }while(token != NULL && strcmp(token, "bye") != 0);
    printf("Program closed successfully!\n");
}
