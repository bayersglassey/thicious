

#ifndef _WORD_H_
#define _WORD_H_

#include "stack.h"


struct word;



struct word {
    char *name;
    stack_action *action;
};



#endif
