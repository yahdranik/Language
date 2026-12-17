#include "backend.h"
#include "../PARSING/HEADERS/Semantic.h"

variable_t* get_variable(backend_t* backend, const char* name)
{
    if (backend == NULL || name == NULL)
    {
        return NULL;
    }

    variable_t* variable = NULL;
    if (scope_table_find_variable(&backend->tree->scope_table, name, &variable) != SCOPE_TABLE_SUCCESS)
    {
        return NULL;
    }

    if (variable->ram_address == SEMANTIC_POISON_ID)
    {
        variable->ram_address = backend->next_ram_address++;
    }

    return variable;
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

    backend_t backend = {};

    backend.tree = tree;
    backend.out_file = out_file;

    backend.next_ram_address = 0;
    backend.label_counter = 0;
    backend.next_scope_index = 1;

    scope_table_t* table = &tree->scope_table;

    if (table->scope_stack.size != 1 || table->scope_stack.data[0] != 0)
    {
        fclose(out_file);
        return TREE_ERROR;
    }

    fprintf(out_file, "; Auto generate code\n\n");
    tree_error_t res = assemb_node(&backend, tree->root);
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
    if (variable == NULL)
    {
        return TREE_ERROR;
    }

    fprintf(backend->out_file, "\tPUSH [%zu]\t\t\t\t\t; %s\n", variable->ram_address, variable->name);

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

    if (variable == NULL)
    {
        return TREE_ERROR;
    }

    if (assemb_node(backend, node->right) == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    fprintf(backend->out_file, "\tPOP [%zu]\t\t\t\t\t; %s\n", variable->ram_address, variable->name);

    return TREE_SUCCESS;
}

// TODO: else
tree_error_t assemb_cond(backend_t* backend, node_t* node)
{
    if (node->left == NULL || node->right == NULL)
    {
        return TREE_ERROR;
    }

    node_t* comparison = node->left;
    if (comparison->type != NODE_OPER || comparison->left == NULL || comparison->right == NULL)
    {
        return TREE_ERROR;
    }

    if (assemb_node(backend, comparison->left) == TREE_ERROR) return TREE_ERROR;
    if (assemb_node(backend, comparison->right) == TREE_ERROR) return TREE_ERROR;

    size_t if_label = backend->label_counter++;
    size_t end_label = backend->label_counter++;

    switch (comparison->value.oper)
    {
        case NODE_ABOVE:
            fprintf(backend->out_file, "\tJA label_%zu\n", if_label);
            break;

        case NODE_BELOW:
            fprintf(backend->out_file, "\tJB label_%zu\n", if_label);
            break;

        case NODE_EQUAL:
            fprintf(backend->out_file, "\tJE label_%zu\n", if_label);
            break;

        case NODE_NOT_EQUAL:
            fprintf(backend->out_file, "\tJNE label_%zu\n", if_label);
            break;

        case NODE_E_ABOVE:
            fprintf(backend->out_file, "\tJAE label_%zu\n", if_label);
            break;

        case NODE_E_BELOW:
            fprintf(backend->out_file, "\tJBE label_%zu\n", if_label);
            break;

        default:
            return TREE_ERROR;
    }

    fprintf(backend->out_file, "\n\tJUMP label_%zu\n", end_label);
    fprintf(backend->out_file, "\nlabel_%zu:\n", if_label);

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

    tree_error_t res = assemb_node(backend, node->right);
    stack_elem_t popped_scope = 0;

    if (stack_pop(&table->scope_stack, &popped_scope) != STK_SUCCESS)
    {
        return TREE_ERROR;
    }
    if (res == TREE_ERROR)
    {
        return TREE_ERROR;
    }
    fprintf(backend->out_file, "\nlabel_%zu:\n", end_label);

    return TREE_SUCCESS;
}

tree_error_t assemb_ret(backend_t* backend, node_t* node)
{
    if (node->left == NULL)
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
