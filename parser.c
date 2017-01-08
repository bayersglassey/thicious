
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#include "parser.h"
#include "str.h"


/*
    main() should (for now) get lines from standard input.
    It's NOT the parser's job to get these lines, nor are these lines gotten via get_c().
    The parser's get_c() should work on these lines, or on raw io buffers, or on char buffers gotten from wherever.

    BACKENDS. E.g. get_token() should have a backend which parses a new token using get_c(), but also a backend
    which uses a pre-lexed list of tokens.
    Likewise, get_c() should be able to use a raw string, or getc(), or whatever else.

    No wait: The streams should not use raw io streams in the backend; or anyway they should implement their own
    blocking.
    So that our REPL can do multi-line stuff.
    Parse_node or whatever should EITHER return a node, an error, or a paused (blocking) version of itself.
    REPL gets lines, feeds them to parser, does different things for node, error, blocking.

    Our types are charstream and tokenstream. They're essentially stacks with finite lookahead.
    Finite meaning: there is a constant upper bound on how far ahead you can look.

*/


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


