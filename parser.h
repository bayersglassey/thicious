
#ifndef _PARSER_H_
#define _PARSER_H_

#define MAX_TOKEN_LEN 20

char *c_buf = NULL;
size_t c_buf_len = 0;
int c_buf_i = 0;

char prev_c='\0';
char cur_c='\0';

void get_c();

void get_line();

void eat_whitespace();

char *parse_token();

#endif
