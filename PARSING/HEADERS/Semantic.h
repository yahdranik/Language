#ifndef SEMANTIC_H
#define SEMANTIC_H

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "../../STACK/stack_func.h"

const size_t INIT_SCOPES_CAPACITY = 16;
const size_t INIT_VARIABLES_CAPACITY = 4;
const size_t SEMANTIC_POISON_ID = 0xBEBEBE;

typedef size_t scope_id_t;
struct variable_t
{
    char* name;
    size_t offset;
    scope_id_t function_scope_id;
};

enum scope_type_t
{
    SCOPE_GLOBAL,
    SCOPE_FUNCTION,
    SCOPE_CONDITION,
    SCOPE_CYCLE
};

struct scope_t
{
    scope_id_t id;
    scope_type_t type;

    variable_t* variables;
    size_t variables_size;
    size_t variables_capacity;
};

struct scope_table_t
{
    scope_t* scopes;
    size_t scopes_size;
    size_t scopes_capacity;

    stack_t scope_stack;

    uint32_t error;
};

enum scope_table_error_t
{
    SCOPE_TABLE_SUCCESS = 0,
    SCOPE_TABLE_ERROR   = 1,
    SCOPE_TABLE_NOT_FOUND = 2
};

enum scope_table_error_codes_t
{
    SCOPE_TABLE_OK               = 0,
    SCOPE_TABLE_NULL_PTR         = 1<<0,
    SCOPE_TABLE_NOT_MEMORY       = 1<<1,
    SCOPE_TABLE_INCORRECT_SCOPE  = 1<<2,
    SCOPE_TABLE_INCORRECT_TABLE  = 1<<3,
    SCOPE_TABLE_STACK_ERROR      = 1<<4
};

scope_table_error_t scope_table_init(scope_table_t* table);
scope_table_error_t scope_table_destroy(scope_table_t* table);
scope_id_t scope_table_add(scope_table_t* table, scope_type_t type);
scope_table_error_t scope_table_leave(scope_table_t* table);
scope_table_error_t scope_table_add_variable(scope_table_t* table, const char* name);
scope_table_error_t scope_table_find_variable(scope_table_t* table, const char* name, variable_t** found_variable);
variable_t* find_variable_in_scope(scope_t* scope, const char* name);

#define SEMANTIC_ENTER_SCOPE(table, type) if (scope_table_add(table, type) == SEMANTIC_POISON_ID) return NULL;
#define SEMANTIC_LEAVE_SCOPE(table) if (scope_table_leave(table) == SCOPE_TABLE_ERROR) return NULL;

#define SEMANTIC_PUT_VAR(table, name) do{                                                                                      \
        variable_t* found_variable = NULL;                                                                                     \
        if (scope_table_find_variable(table, name, &found_variable) == SCOPE_TABLE_NOT_FOUND)                                  \
        {                                                                                                                      \
            if (scope_table_add_variable(table, name) == SCOPE_TABLE_ERROR) return NULL;                   \
        }                                                                                                                      \
    } while (0)            
            
#define SEMANTIC_CHECK_VAR(table, name) do{                                                                                    \
        variable_t* found_variable = NULL;                                                                                     \
        if (scope_table_find_variable(table, name, &found_variable) != SCOPE_TABLE_SUCCESS) Syntax_Error(tree, tokens);        \
    } while(0)
#endif
