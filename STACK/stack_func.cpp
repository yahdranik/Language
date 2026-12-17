
#include "stack_func.h"

stack_err_t stack_initialise(stack_t* variable, size_t init_capacity)
{
    if (variable == NULL) return STK_ERROR;
    if (init_capacity < 1) return STK_ERROR;

    variable->data = (stack_elem_t*) calloc(init_capacity, sizeof(stack_elem_t));
    if (variable->data == NULL) return STK_ERROR;

    variable->capacity = init_capacity;
    variable->size = 0;

    return STK_SUCCESS;
}

stack_err_t stack_destroy(stack_t* variable)
{
    if (variable == NULL) return STK_ERROR;
    if (variable->data == NULL) return STK_ERROR;

    free(variable->data);
    variable->data = NULL;

    variable->size = 0;
    variable->capacity = 0;

    return STK_SUCCESS;
}

stack_err_t stack_push(stack_t* variable, stack_elem_t elem)
{
    if (variable == NULL || variable->data == NULL) return STK_ERROR;

    if (variable->size == variable->capacity)
    {
        if (stack_realloc_up(variable) == STK_ERROR) return STK_ERROR;
    }

    variable->data[variable->size] = elem;
    variable->size++;

    return STK_SUCCESS;
}

stack_err_t stack_pop(stack_t* variable, stack_elem_t* elem)
{
    if (variable == NULL || variable->data == NULL || elem == NULL) return STK_ERROR;
    if (variable->size == 0) return STK_ERROR;

    *elem = variable->data[variable->size - 1];
    variable->size--;

    if (variable->capacity > INIT_STACK_CAPACITY && variable->size <= variable->capacity / (FACTOR * FACTOR))
    {
        stack_realloc_down(variable);
    }

    return STK_SUCCESS;
}

stack_err_t stack_realloc_up(stack_t* variable)
{
    if (variable == NULL || variable->data == NULL) return STK_ERROR;

    size_t new_capacity = variable->capacity * FACTOR;
    stack_elem_t* new_data = (stack_elem_t*) realloc(variable->data, new_capacity * sizeof(stack_elem_t));

    if (new_data == NULL) return STK_ERROR;

    variable->data = new_data;
    variable->capacity = new_capacity;

    return STK_SUCCESS;
}

stack_err_t stack_realloc_down(stack_t* variable)
{
    if (variable == NULL || variable->data == NULL) return STK_ERROR;
    if (variable->capacity <= INIT_STACK_CAPACITY) return STK_SUCCESS;

    size_t new_capacity = variable->capacity / FACTOR;
    if (new_capacity < INIT_STACK_CAPACITY)
    {
        new_capacity = INIT_STACK_CAPACITY;
    }

    if (new_capacity < variable->size) return STK_ERROR;

    stack_elem_t* new_data = (stack_elem_t*) realloc(variable->data, new_capacity * sizeof(stack_elem_t));

    if (new_data == NULL) return STK_ERROR;

    variable->data = new_data;
    variable->capacity = new_capacity;

    return STK_SUCCESS;
}
