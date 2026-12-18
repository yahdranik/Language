
#include "../HEADERS/Semantic.h"

scope_t* get_current_scope(scope_table_t* table)
{
    if (table == NULL || table->scope_stack.size == 0) return NULL;

    scope_id_t current_id = table->scope_stack.data[table->scope_stack.size - 1];

    if (current_id >= table->scopes_size)
    {
        table->error |= SCOPE_TABLE_INCORRECT_SCOPE;
        return NULL;
    }

    return &table->scopes[current_id];
}

scope_table_error_t scope_realloc(scope_table_t* table)
{
    if (table == NULL)
    {
        return SCOPE_TABLE_ERROR;
    }

    size_t new_capacity = table->scopes_capacity * 2;

    scope_t* new_scopes = (scope_t*) realloc(table->scopes, new_capacity * sizeof(scope_t));

    if (new_scopes == NULL)
    {
        table->error |= SCOPE_TABLE_NOT_MEMORY;
        return SCOPE_TABLE_ERROR;
    }

    table->scopes = new_scopes;
    table->scopes_capacity = new_capacity;

    return SCOPE_TABLE_SUCCESS;
}

scope_table_error_t variables_realloc(scope_t* scope)
{
    if (scope == NULL)
    {
        return SCOPE_TABLE_ERROR;
    }
    size_t new_capacity = scope->variables_capacity * 2;

    variable_t* new_variables = (variable_t*) realloc(scope->variables, new_capacity * sizeof(variable_t));
    if (new_variables == NULL)
    {
        return SCOPE_TABLE_ERROR;
    }

    scope->variables = new_variables;
    scope->variables_capacity = new_capacity;

    return SCOPE_TABLE_SUCCESS;
}

variable_t* find_variable_in_scope(scope_t* scope, const char* name)
{
    if (scope == NULL || name == NULL) return NULL;

    for (size_t i = 0; i < scope->variables_size; i++)
    {
        if (strcmp(scope->variables[i].name, name) == 0)
        {
            return &scope->variables[i];
        }
    }

    return NULL;
}


scope_table_error_t scope_table_find_variable(scope_table_t* table, const char* name, variable_t** found_variable)
{
    if (table == NULL || name == NULL || found_variable == NULL)
    {
        return SCOPE_TABLE_ERROR;
    }

    *found_variable = NULL;
    if (table->scope_stack.size == 0 || table->scopes_size == 0)
    {
        table->error |= SCOPE_TABLE_INCORRECT_TABLE;
        return SCOPE_TABLE_ERROR;
    }

    for (size_t i = table->scope_stack.size; i > 0; i--)
    {
        scope_id_t scope_id = table->scope_stack.data[i - 1];
        if (scope_id >= table->scopes_size)
        {
            table->error |= SCOPE_TABLE_INCORRECT_SCOPE;
            return SCOPE_TABLE_ERROR;
        }

        scope_t* scope = &table->scopes[scope_id];
        *found_variable = find_variable_in_scope(scope, name);

        if (*found_variable != NULL)
        {
            return SCOPE_TABLE_SUCCESS;
        }

        if (scope->type == SCOPE_FUNCTION)
        {
            break;
        }
    }

    *found_variable = find_variable_in_scope(&table->scopes[0], name);
    if (*found_variable != NULL)
    {
        return SCOPE_TABLE_SUCCESS;
    }

    return SCOPE_TABLE_NOT_FOUND;
}

scope_table_error_t scope_table_init(scope_table_t* table)
{
    if (table == NULL) return SCOPE_TABLE_ERROR;

    table->scopes = NULL;
    table->scopes_size = 0;
    table->scopes_capacity = INIT_SCOPES_CAPACITY;
    table->error = SCOPE_TABLE_OK;

    table->scope_stack.data = NULL;
    table->scope_stack.size = 0;
    table->scope_stack.capacity = 0;

    table->scopes = (scope_t*) calloc(table->scopes_capacity, sizeof(scope_t));

    if (table->scopes == NULL)
    {
        table->error |= SCOPE_TABLE_NOT_MEMORY;
        return SCOPE_TABLE_ERROR;
    }

    if (stack_initialise(&table->scope_stack, INIT_SCOPES_CAPACITY) != STK_SUCCESS)
    {
        free(table->scopes);
        table->scopes = NULL;

        table->error |= SCOPE_TABLE_NOT_MEMORY;
        return SCOPE_TABLE_ERROR;
    }

    scope_t* global_scope = &table->scopes[0];
    global_scope->id = 0;
    global_scope->type = SCOPE_GLOBAL;

    global_scope->variables = (variable_t*) calloc(INIT_VARIABLES_CAPACITY, sizeof(variable_t));
    if (global_scope->variables == NULL)
    {
        stack_destroy(&table->scope_stack);

        free(table->scopes);
        table->scopes = NULL;

        table->error |= SCOPE_TABLE_NOT_MEMORY;
        return SCOPE_TABLE_ERROR;
    }

    global_scope->variables_size = 0;
    global_scope->variables_capacity = INIT_VARIABLES_CAPACITY;

    if (stack_push(&table->scope_stack, 0) == STK_ERROR)
    {
        free(global_scope->variables);
        global_scope->variables = NULL;

        stack_destroy(&table->scope_stack);

        free(table->scopes);
        table->scopes = NULL;
        table->error |= SCOPE_TABLE_STACK_ERROR;
        return SCOPE_TABLE_ERROR;
    }

    table->scopes_size = 1;

    return SCOPE_TABLE_SUCCESS;
}


scope_table_error_t scope_table_destroy(scope_table_t* table)
{
    if (table == NULL) return SCOPE_TABLE_ERROR;

    for (size_t i = 0; i < table->scopes_size; i++)
    {
        scope_t* scope = &table->scopes[i];
        for (size_t j = 0; j < scope->variables_size; j++)
        {
            free(scope->variables[j].name);
        }
        free(scope->variables);
        scope->variables = NULL;
    }

    free(table->scopes);
    table->scopes = NULL;
    table->scopes_size = 0;
    table->scopes_capacity = 0;

    if (table->scope_stack.data != NULL)
    {
        stack_destroy(&table->scope_stack);
    }

    return SCOPE_TABLE_SUCCESS;
}

scope_id_t scope_table_add(scope_table_t* table, scope_type_t type)
{
    if (table == NULL)
    {
        return SEMANTIC_POISON_ID;
    }

    if (table->scopes_size >= table->scopes_capacity)
    {
        if (scope_realloc(table) != SCOPE_TABLE_SUCCESS)
        {
            return SEMANTIC_POISON_ID;
        }
    }

    scope_t* new_scope = &table->scopes[table->scopes_size];
    new_scope->id = table->scopes_size;
    new_scope->type = type;
    new_scope->variables = (variable_t*) calloc(INIT_VARIABLES_CAPACITY, sizeof(variable_t));
    if (new_scope->variables == NULL)
    {
        table->error |= SCOPE_TABLE_NOT_MEMORY;
        return SEMANTIC_POISON_ID;
    }

    new_scope->variables_size = 0;
    new_scope->variables_capacity = INIT_VARIABLES_CAPACITY;
    if (stack_push(&table->scope_stack, new_scope->id) != STK_SUCCESS)
    {
        free(new_scope->variables);
        new_scope->variables = NULL;
        table->error |= SCOPE_TABLE_STACK_ERROR;
        return SEMANTIC_POISON_ID;
    }

    table->scopes_size++;
    return new_scope->id;
}

scope_table_error_t scope_table_leave(scope_table_t* table)
{
    if (table == NULL)
    {
        return SCOPE_TABLE_ERROR;
    }
    if (table->scope_stack.size <= 1)
    {
        table->error |= SCOPE_TABLE_INCORRECT_SCOPE;
        return SCOPE_TABLE_ERROR;
    }

    stack_elem_t left_scope = 0;
    if (stack_pop(&table->scope_stack, &left_scope) != STK_SUCCESS)
    {
        table->error |= SCOPE_TABLE_INCORRECT_TABLE;
        return SCOPE_TABLE_ERROR;
    }

    return SCOPE_TABLE_SUCCESS;
}


scope_table_error_t scope_table_add_variable(scope_table_t* table, const char* name)
{
    if (table == NULL || name == NULL)
    {
        return SCOPE_TABLE_ERROR;
    }

    scope_t* current_scope = get_current_scope(table);
    if (current_scope == NULL)
    {
        return SCOPE_TABLE_ERROR;
    }

    if (find_variable_in_scope(current_scope, name) != NULL)
    {
        table->error |= SCOPE_TABLE_INCORRECT_TABLE;
        return SCOPE_TABLE_ERROR;
    }

    if (current_scope->variables_size == current_scope->variables_capacity)
    {
        if (variables_realloc(current_scope) == SCOPE_TABLE_ERROR)
        {
            table->error |= SCOPE_TABLE_NOT_MEMORY;
            return SCOPE_TABLE_ERROR;
        }
    }

    char* new_name = (char*) calloc(strlen(name) + 1, sizeof(char));
    if (new_name == NULL)
    {
        table->error |= SCOPE_TABLE_NOT_MEMORY;
        return SCOPE_TABLE_ERROR;
    }

    memcpy(new_name, name, strlen(name) + 1);
    variable_t* new_variable = &current_scope->variables[current_scope->variables_size];

    new_variable->name = new_name;
    new_variable->offset = SEMANTIC_POISON_ID;
    new_variable->function_scope_id = SEMANTIC_POISON_ID;

    for (size_t i = table->scope_stack.size; i > 0; i--)
    {
        scope_id_t scope_id = table->scope_stack.data[i - 1];

        if (scope_id >= table->scopes_size)
        {
            table->error |= SCOPE_TABLE_INCORRECT_SCOPE;
            free(new_name);
            new_variable->name = NULL;
            return SCOPE_TABLE_ERROR;
        }

        scope_t* scope = &table->scopes[scope_id];
        if (scope->type == SCOPE_FUNCTION)
        {
            new_variable->function_scope_id = scope_id;
            break;
        }
    }

    current_scope->variables_size++;

    return SCOPE_TABLE_SUCCESS;
}