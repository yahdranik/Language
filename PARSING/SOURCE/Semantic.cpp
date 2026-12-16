#include "../HEADERS/Semantic.h"

scope_table_error_t scope_table_init(scope_table_t* table)
{
    if (table == NULL)
    {
        return SCOPE_TABLE_ERROR;
    }

    table->scopes = (scope_t*) calloc(INIT_SCOPES_CAPACITY, sizeof(scope_t));
    if (table->scopes == NULL)
    {
        table->error |= SCOPE_TABLE_NOT_MEMORY;
        return SCOPE_TABLE_ERROR;
    }

    table->size = 1;
    table->capacity = INIT_SCOPES_CAPACITY;

    table->current_scope = 0;
    table->scopes[0].id = 0;
    table->scopes[0].parent_id = POISON_ID;
    table->error = SCOPE_TABLE_OK;

    return SCOPE_TABLE_SUCCESS;
}

scope_table_error_t scope_table_destroy(scope_table_t* table)
{
    if (table == NULL)
    {
        return SCOPE_TABLE_ERROR;
    }

    free(table->scopes);
    table->scopes = NULL;

    table->size = 0;
    table->capacity = 0;
    table->current_scope = POISON_ID;
    table->error = SCOPE_TABLE_OK;

    return SCOPE_TABLE_SUCCESS;
}

scope_id_t scope_table_add(scope_table_t* table)
{
    if (table == NULL) return POISON_ID;

    if  (table->scopes == NULL)
    {
        table->error |= SCOPE_TABLE_NULL_PTR;
        return POISON_ID;
    }
    if (table->current_scope >= table->size)
    {
        table->error |= SCOPE_TABLE_INCORRECT_TABLE;
        return POISON_ID;
    }

    if (table->size == table->capacity)
    {
        size_t new_capacity = table->capacity * 2;
        scope_t* new_scopes = (scope_t*) realloc(table->scopes, new_capacity * sizeof(scope_t));

        if (new_scopes == NULL)
        {
            table->error |= SCOPE_TABLE_INCORRECT_SCOPE;
            return POISON_ID;
        }

        table->scopes = new_scopes;
        table->capacity = new_capacity;
    }

    scope_id_t new_scope_id = table->size;

    table->scopes[new_scope_id].id = new_scope_id;
    table->scopes[new_scope_id].parent_id = table->current_scope;

    table->size++;
    table->current_scope = new_scope_id;

    return new_scope_id;
}

scope_table_error_t scope_table_leave(scope_table_t* table)
{
    if (table == NULL) return SCOPE_TABLE_ERROR;

    if (table->scopes == NULL)
    {
        table->error |= SCOPE_TABLE_NULL_PTR;
        return SCOPE_TABLE_ERROR;
    }
    if (table->current_scope >= table->size)
    {
        table->error |= SCOPE_TABLE_INCORRECT_TABLE;
        return SCOPE_TABLE_ERROR;
    }

    if (table->current_scope == 0)
    {
        return SCOPE_TABLE_SUCCESS;
    }

    table->current_scope = table->scopes[table->current_scope].parent_id;
    return SCOPE_TABLE_SUCCESS;
}

