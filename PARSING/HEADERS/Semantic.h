#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

const size_t INIT_SCOPES_CAPACITY = 16;
const size_t POISON_ID = 0xBEBEBE;

typedef size_t scope_id_t;
struct scope_t
{
    scope_id_t id;
    scope_id_t parent_id;
};

struct scope_table_t
{
    scope_t* scopes;
    size_t size;
    size_t capacity;

    scope_id_t current_scope;
    uint32_t error;
};

enum scope_table_error_t
{
    SCOPE_TABLE_SUCCESS = 0,
    SCOPE_TABLE_ERROR   = 1
};

enum scope_table_error
{
    SCOPE_TABLE_OK               = 0,
    SCOPE_TABLE_NULL_PTR         = 1 << 0,
    SCOPE_TABLE_NOT_MEMORY       = 1 << 1,
    SCOPE_TABLE_INCORRECT_SCOPE  = 1 << 2,
    SCOPE_TABLE_INCORRECT_TABLE  = 1 << 3
};

scope_table_error_t scope_table_init(scope_table_t* table);
scope_table_error_t scope_table_destroy(scope_table_t* table);
scope_id_t scope_table_add(scope_table_t* table);
scope_table_error_t scope_table_leave(scope_table_t* table);

#endif