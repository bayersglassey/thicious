
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#include "parser.h"
#include "str.h"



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


