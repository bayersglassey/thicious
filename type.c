
#include "type.h"


Type type_NULL;



void type_static_init(){
    type_NULL = {
        .data = &(struct type_data){
            .name = "NULL-type"
        }
    }
}
