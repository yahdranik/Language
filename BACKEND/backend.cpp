#include "backend.h"
#include "../PARSING/HEADERS/Semantic.h"

variable_t* get_variable(backend_t* backend, const char* name)
{
    if (backend == NULL || backend->tree == NULL || name == NULL)
    {
        return NULL;
    }

    variable_t* variable = NULL;
    scope_table_t* table = &backend->tree->scope_table;

    if (scope_table_find_variable(table, name, &variable) != SCOPE_TABLE_SUCCESS)
    {
        return NULL;
    }

    return variable;
}

tree_error_t assign_variable_offset(backend_t* backend, variable_t* variable)
{
    if (backend == NULL || backend->tree == NULL || variable == NULL)
    {
        return TREE_ERROR;
    }

    if (variable->offset != SEMANTIC_POISON_ID)
    {
        return TREE_SUCCESS;
    }

    if (variable->function_scope_id == SEMANTIC_POISON_ID)
    {
        variable->offset = backend->next_ram_address++;
        return TREE_SUCCESS;
    }
    if (variable->function_scope_id >= backend->tree->scope_table.scopes_size ||
        backend->tree->scope_table.scopes[variable->function_scope_id].type != SCOPE_FUNCTION || backend->next_frame_offsets == NULL)
    {
        return TREE_ERROR;
    }

    variable->offset = backend->next_frame_offsets[variable->function_scope_id]++;
    return TREE_SUCCESS;
}

tree_error_t assign_all_variable_offsets(backend_t* backend)
{
    if (backend == NULL || backend->tree == NULL)
    {
        return TREE_ERROR;
    }

    scope_table_t* table = &backend->tree->scope_table;
    for (size_t i = 0; i < table->scopes_size; i++)
    {
        if (table->scopes[i].type == SCOPE_FUNCTION)
        {
            backend->next_frame_offsets[i] = 1;
        }
    }

    for (size_t i = 0; i < table->scopes_size; i++)
    {
        scope_t* scope = &table->scopes[i];

        for (size_t j = 0; j < scope->variables_size; j++)
        {
            if (assign_variable_offset(backend, &scope->variables[j]) == TREE_ERROR)
            {
                return TREE_ERROR;
            }
        }
    }

    return TREE_SUCCESS;
}

scope_id_t get_next_condition_scope(backend_t* backend)
{
    scope_table_t* table = &backend->tree->scope_table;
    while (backend->next_scope_index < table->scopes_size)
    {
        scope_id_t scope_id = backend->next_scope_index++;
        if (table->scopes[scope_id].type == SCOPE_CONDITION)
        {
            return scope_id;
        }
    }

    return SEMANTIC_POISON_ID;
}

scope_id_t get_next_cycle_scope(backend_t* backend)
{
    scope_table_t* table = &backend->tree->scope_table;
    while (backend->next_scope_index < table->scopes_size)
    {
        scope_id_t scope_id = backend->next_scope_index++;
        if (table->scopes[scope_id].type == SCOPE_CYCLE)
        {
            return scope_id;
        }
    }

    return SEMANTIC_POISON_ID;
}

tree_error_t assembler_tree(tree_t* tree, const char* file_name)
{
    if (tree == NULL || file_name == NULL || tree->root == NULL)
    {
        return TREE_ERROR;
    }

    FILE* out_file = fopen(file_name, "w");
    if (out_file == NULL)
    {
        tree->error |= TREE_FILE_NOT_OPEN;
        return TREE_ERROR;
    }

    scope_table_t* table = &tree->scope_table;
    if (table->scope_stack.size != 1 || table->scope_stack.data[0] != 0)
    {
        fclose(out_file);
        return TREE_ERROR;
    }

    backend_t backend = {};
    backend.tree = tree;
    backend.out_file = out_file;
    backend.next_ram_address = 0;
    backend.label_counter = 0;
    backend.next_scope_index = 1;

    backend.next_frame_offsets = (size_t*) calloc(table->scopes_size, sizeof(size_t));
    if (backend.next_frame_offsets == NULL)
    {
        fclose(out_file);
        return TREE_ERROR;
    }

    if (assign_all_variable_offsets(&backend) == TREE_ERROR)
    {
        free(backend.next_frame_offsets);
        fclose(out_file);
        return TREE_ERROR;
    }

    fprintf(out_file, "; Auto generate code\n\n");
    tree_error_t res = assemb_node(&backend, tree->root);

    free(backend.next_frame_offsets);
    fclose(out_file);

    return res;
}

tree_error_t assemb_node(backend_t* backend, node_t* node)
{
    if (backend == NULL || node == NULL)
    {
        return TREE_ERROR;
    }

    switch (node->type)
    {
        case NODE_NUM:
            return assemb_num(backend, node);

        case NODE_VAR:
            return assemb_var(backend, node);

        case NODE_OPER:
            switch (node->value.oper)
            {
                case NODE_ADD:
                    return assemb_add(backend, node);

                case NODE_SUB:
                    return assemb_sub(backend, node);

                case NODE_MUL:
                    return assemb_mul(backend, node);

                case NODE_DIV:
                    return assemb_div(backend, node);

                case NODE_DEG:
                    return assemb_deg(backend, node);

                case NODE_SEQ:
                    return assemb_seq(backend, node);

                case NODE_ASSIGN:
                    return assemb_assign(backend, node);

                case NODE_COND:
                    return assemb_cond(backend, node);

                case NODE_PRINT:
                    return assemb_print(backend, node);

                case NODE_END:
                    return assemb_end(backend, node);
                
                case NODE_RET:
                    return assemb_ret(backend, node);

                case NODE_WHILE:
                    return assemb_cycle(backend, node);

                case NODE_BREAK:
                    return assemb_break(backend, node);

                default:
                    printf("Unknown operator: %d\n", node->value.oper);
                    return TREE_ERROR;
            }

        default:
            return TREE_ERROR;
    }
}

tree_error_t assemb_num(backend_t* backend, node_t* node)
{
    fprintf(backend->out_file, "\tPUSH %lg\n", node->value.num);
    return TREE_SUCCESS;
}

tree_error_t assemb_var(backend_t* backend, node_t* node)
{
    variable_t* variable = get_variable(backend, node->value.str);
    if (variable == NULL || variable->offset == SEMANTIC_POISON_ID)
    {
        return TREE_ERROR;
    }

    if (variable->function_scope_id == SEMANTIC_POISON_ID)
    {
        fprintf(backend->out_file, "\tPUSH [%zu]\t\t; %s\n", variable->offset, variable->name);
    }
    else
    {
        fprintf(backend->out_file,"\tPUSH Ax\n"
                                  "\tPUSH %zu\n"
                                  "\tADD\n"
                                  "\tPOP Cx\n"
                                  "\tPUSH [Cx]\t\t; %s\n", variable->offset, variable->name);
    }

    return TREE_SUCCESS;
}

tree_error_t assemb_add(backend_t* backend, node_t* node)
{
    if (assemb_node(backend, node->left) == TREE_ERROR) return TREE_ERROR;
    if (assemb_node(backend, node->right) == TREE_ERROR) return TREE_ERROR;

    fprintf(backend->out_file, "\tADD\n");

    return TREE_SUCCESS;
}

tree_error_t assemb_sub(backend_t* backend, node_t* node)
{
    if (assemb_node(backend, node->left) == TREE_ERROR) return TREE_ERROR;
    if (assemb_node(backend, node->right) == TREE_ERROR) return TREE_ERROR;

    fprintf(backend->out_file, "\tSUB\n");

    return TREE_SUCCESS;
}

tree_error_t assemb_mul(backend_t* backend, node_t* node)
{
    if (assemb_node(backend, node->left) == TREE_ERROR) return TREE_ERROR;
    if (assemb_node(backend, node->right) == TREE_ERROR) return TREE_ERROR;

    fprintf(backend->out_file, "\tMUL\n");

    return TREE_SUCCESS;
}

tree_error_t assemb_div(backend_t* backend, node_t* node)
{
    if (assemb_node(backend, node->left) == TREE_ERROR) return TREE_ERROR;
    if (assemb_node(backend, node->right) == TREE_ERROR) return TREE_ERROR;

    fprintf(backend->out_file, "\tDIV\n");

    return TREE_SUCCESS;
}

tree_error_t assemb_deg(backend_t* backend, node_t* node)  // NOTE: очень костыль это только для корня
{
    if (node->left == NULL || node->right == NULL)
    {
        return TREE_ERROR;
    }

    node_t* power = node->right;

    if (power->type != NODE_OPER || power->value.oper != NODE_DIV || power->left == NULL || 
        power->right == NULL || power->left->type != NODE_NUM || power->right->type != NODE_NUM || 
        power->left->value.num != 1 || power->right->value.num != 2)
    {
        return TREE_ERROR;
    }

    if (assemb_node(backend, node->left) == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    fprintf(backend->out_file, "\tSQR\n");

    return TREE_SUCCESS;
}

tree_error_t assemb_seq(backend_t* backend, node_t* node)
{
    //printf("SEQ: left = %p, right = %p\n", node->left, node->right);

    if (node->left != NULL && assemb_node(backend, node->left) == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    if (node->right != NULL && assemb_node(backend, node->right) == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    return TREE_SUCCESS;
}

tree_error_t assemb_assign(backend_t* backend, node_t* node)
{
    if (node->left == NULL || node->right == NULL || node->left->type != NODE_VAR)
    {
        return TREE_ERROR;
    }

    variable_t* variable = get_variable(backend, node->left->value.str);

    if (variable == NULL || variable->offset == SEMANTIC_POISON_ID)
    {
        return TREE_ERROR;
    }

    if (assemb_node(backend, node->right) == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    if (variable->function_scope_id == SEMANTIC_POISON_ID)
    {
        fprintf(backend->out_file, "\tPOP [%zu]\t\t; %s\n", variable->offset, variable->name);
    }
    else
    {
        fprintf(backend->out_file, "\tPUSH Ax\n"
                                    "\tPUSH %zu\n"
                                    "\tADD\n"
                                    "\tPOP Cx\n"
                                    "\tPOP [Cx]\t\t\t; %s\n",
                variable->offset, variable->name);}

    return TREE_SUCCESS;
}

tree_error_t assemb_cond(backend_t* backend, node_t* node)
{
    if (backend == NULL || node == NULL || node->left == NULL || node->right == NULL)
    {
        return TREE_ERROR;
    }

    node_t* comparison = node->left;
    node_t* if_body = node->right;
    node_t* else_body = NULL;

    if (comparison->type != NODE_OPER || comparison->left == NULL || comparison->right == NULL)
    {
        return TREE_ERROR;
    }

    if (node->right->type == NODE_OPER && node->right->value.oper == NODE_SEQ &&
        node->right->right != NULL && node->right->right->type == NODE_OPER && node->right->right->value.oper == NODE_ELSE)
    {
        if_body = node->right->left;
        else_body = node->right->right->left;
    }

    if (if_body == NULL)
    {
        return TREE_ERROR;
    }

    size_t if_label = backend->label_counter++;
    size_t end_label = backend->label_counter++;
    size_t else_label = (else_body != NULL) ? backend->label_counter++ : end_label;

    if (assemb_node(backend, comparison->left) == TREE_ERROR)
        return TREE_ERROR;
    if (assemb_node(backend, comparison->right) == TREE_ERROR)
        return TREE_ERROR;

    switch (comparison->value.oper)
    {
        case NODE_ABOVE:
            fprintf(backend->out_file, "\tJA label_%zu\n", if_label);
            fprintf(backend->out_file, "\tJUMP label_%zu\n", else_label);
            break;

        case NODE_BELOW:
            fprintf(backend->out_file, "\tJB label_%zu\n", if_label);
            fprintf(backend->out_file, "\tJUMP label_%zu\n", else_label);
            break;

        case NODE_EQUAL:
            fprintf(backend->out_file, "\tJE label_%zu\n", if_label);
            fprintf(backend->out_file, "\tJUMP label_%zu\n", else_label);
            break;

        case NODE_NOT_EQUAL:
            fprintf(backend->out_file, "\tJNE label_%zu\n", if_label);
            fprintf(backend->out_file, "\tJUMP label_%zu\n", else_label);
            break;

        case NODE_E_ABOVE:
            fprintf(backend->out_file, "\tJB label_%zu\n", else_label);
            break;

        case NODE_E_BELOW:
            fprintf(backend->out_file, "\tJA label_%zu\n", else_label);
            break;

        default:
            return TREE_ERROR;
    }

    fprintf(backend->out_file, "\nlabel_%zu:\n", if_label);
    if (assemb_condition_body(backend, if_body) == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    fprintf(backend->out_file, "\tJUMP label_%zu\n", end_label);
    if (else_body != NULL)
    {
        fprintf(backend->out_file, "\nlabel_%zu:\n", else_label);
        if (assemb_condition_body(backend, else_body) == TREE_ERROR)
        {
            return TREE_ERROR;
        }
    }

    fprintf(backend->out_file, "\nlabel_%zu:\n", end_label);
    return TREE_SUCCESS;
}

tree_error_t assemb_cond_body(backend_t* backend, node_t* body)
{
    if (backend == NULL || body == NULL)
    {
        return TREE_ERROR;
    }

    scope_id_t condition_scope = get_next_condition_scope(backend);

    if (condition_scope == SEMANTIC_POISON_ID)
    {
        return TREE_ERROR;
    }

    scope_table_t* table = &backend->tree->scope_table;

    if (stack_push(&table->scope_stack, condition_scope) != STK_SUCCESS)
    {
        return TREE_ERROR;
    }

    tree_error_t res = assemb_node(backend, body);

    stack_elem_t popped_scope = 0;

    if (stack_pop(&table->scope_stack, &popped_scope) != STK_SUCCESS)
    {
        return TREE_ERROR;
    }

    return res;
}


tree_error_t assemb_cycle(backend_t* backend, node_t* node)
{
    if (backend == NULL || node == NULL || node->left == NULL || node->right == NULL || backend->cycle_end_labels == NULL)
    {
        return TREE_ERROR;
    }

    size_t start_label = backend->label_counter++;
    size_t end_label = backend->label_counter++;

    fprintf(backend->out_file, "\nlabel_%zu:\n", start_label);
    node_t* comparison = node->left;

    if (comparison->type != NODE_OPER || comparison->left == NULL || comparison->right == NULL)
    {
        return TREE_ERROR;
    }

    if (assemb_node(backend, comparison->left) == TREE_ERROR)
        return TREE_ERROR;
    if (assemb_node(backend, comparison->right) == TREE_ERROR)
        return TREE_ERROR;

    switch (comparison->value.oper)
    {
        case NODE_ABOVE:
            fprintf(backend->out_file, "\tJB label_%zu\n", end_label);
            fprintf(backend->out_file, "\tJE label_%zu\n", end_label);
            break;

        case NODE_BELOW:
            fprintf(backend->out_file, "\tJA label_%zu\n", end_label);
            fprintf(backend->out_file, "\tJE label_%zu\n", end_label);
            break;

        case NODE_EQUAL:
            fprintf(backend->out_file, "\tJNE label_%zu\n", end_label);
            break;

        case NODE_NOT_EQUAL:
            fprintf(backend->out_file, "\tJE label_%zu\n", end_label);
            break;

        case NODE_E_ABOVE:
            fprintf(backend->out_file, "\tJB label_%zu\n", end_label);
            break;

        case NODE_E_BELOW:
            fprintf(backend->out_file, "\tJA label_%zu\n", end_label);
            break;

        default:
            return TREE_ERROR;
    }

    backend->cycle_end_labels[backend->cycle_depth++] = end_label;

    scope_id_t cycle_scope = get_next_cycle_scope(backend);
    if (cycle_scope == SEMANTIC_POISON_ID)
    {
        return TREE_ERROR;
    }

    scope_table_t* table = &backend->tree->scope_table;
    if (stack_push(&table->scope_stack, cycle_scope) != STK_SUCCESS)
    {
        return TREE_ERROR;
    }

    if (assemb_node(backend, node->right) == TREE_ERROR)
    {
        return TREE_ERROR;
    }
    stack_elem_t popped_scope = 0;
    if (stack_pop(&table->scope_stack, &popped_scope) != STK_SUCCESS)
    {
        return TREE_ERROR;
    }

    backend->cycle_depth--;
    fprintf(backend->out_file, "\tJUMP label_%zu\n", start_label);
    fprintf(backend->out_file, "\nlabel_%zu:\n", end_label);

    return TREE_SUCCESS;
}


tree_error_t assemb_break(backend_t* backend, node_t* node)
{
    if (backend == NULL || backend->cycle_end_labels == NULL || backend->cycle_depth == 0)
    {
        return TREE_ERROR;
    }

    size_t end_label = backend->cycle_end_labels[backend->cycle_depth - 1];
    fprintf(backend->out_file, "\tJUMP label_%zu\n", end_label);

    return TREE_SUCCESS;
}

tree_error_t assemb_ret(backend_t* backend, node_t* node)
{
    if (node == NULL || node->left == NULL)
    {
        return TREE_ERROR;
    }
    if (assemb_node(backend, node->left) == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    fprintf(backend->out_file, "\tRET\n");

    return TREE_SUCCESS;
}

tree_error_t assemb_print(backend_t* backend, node_t* node)
{
    if (node->left == NULL)
    {
        return TREE_ERROR;
    }

    if (assemb_node(backend, node->left) == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    fprintf(backend->out_file, "\tOUT\n");

    return TREE_SUCCESS;
}

tree_error_t assemb_end(backend_t* backend, node_t* node)
{
    fprintf(backend->out_file, "\tHLT\n");

    return TREE_SUCCESS;
}
