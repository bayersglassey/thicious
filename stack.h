

#ifndef _STACK_H_
#define _STACK_H_

#include "item.h"


struct stack;

typedef void stack_action(struct stack *);




struct stack *new_stack(struct stack *prev, int prev_overlap, int len);



#endif
