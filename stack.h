

#ifndef _STACK_H_
#define _STACK_H_


struct stack;

typedef void stack_action(struct stack *);




struct stack {
    struct stack *prev;
    int prev_overlap;
    int len;
    struct item items[];
};



struct stack *new_stack(struct stack *prev, int prev_overlap, int len);



#endif
