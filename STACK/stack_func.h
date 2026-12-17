
#ifndef STACK_FUNC_H
#define STACK_FUNC_H

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

#define INIT_STACK_CAPACITY 16
#define FACTOR 2

#define POISON_ID = 0xBEBEBE

typedef size_t scope_id_t;
typedef size_t stack_elem_t;

struct stack_t
{
    stack_elem_t* data;
    size_t size;
    size_t capacity;
};

enum stack_err_t
{
    STK_SUCCESS = 0,
    STK_ERROR   = 1
};

stack_err_t stack_initialise(stack_t* variable, size_t init_capacity);
stack_err_t stack_destroy(stack_t* variable);
stack_err_t stack_push(stack_t* variable, stack_elem_t elem);
stack_err_t stack_pop(stack_t* variable, stack_elem_t* elem);
stack_err_t stack_realloc_up(stack_t* variable);
stack_err_t stack_realloc_down(stack_t* variable);

#endif
