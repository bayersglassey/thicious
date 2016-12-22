
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


#include "stack.h"


struct stack {
    struct stack *prev;
    int prev_overlap;
    int len;
    struct item items[];
};


struct stack *new_stack(struct stack *prev, int prev_overlap, int len){
    struct stack *stack = malloc(sizeof(struct stack) + sizeof(struct item) * len);
    stack->prev = prev;
    stack->prev_overlap = prev_overlap;
    stack->len = len;
    {
        //int i=0;
        for(int i=0; i<len; i++){
            //init_item_null(stack->items[i]);
        }
    }
    return stack;
}

