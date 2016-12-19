
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#include "parser.h"

typedef int bool;
#define true 1
#define false 0



// Values are NOT boxed, but they are required to all be the same size. They all consist of header + body.
// Header is probably just a pointer to a "type". Body is generally a pointer to the data -- often an owned pointer,
// but it's up to the type. The type knows how to copy itself and delete itself (and WHETHER those actions are possible).
// It is required that memcpying, moving, etc a value does not invalidate its data.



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
