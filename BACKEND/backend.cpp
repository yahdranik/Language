#include "Backend.h"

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

    tree_error_t res = assemb_node(out_file, tree->root);
    fclose(out_file);

    return res;
}

tree_error_t assemb_node(FILE* out_file, node_t* node)
{
    if (out_file == NULL || node == NULL)
    {
        return TREE_ERROR;
    }

    switch (node->type)
    {
        case NODE_NUM:
            return assemb_num(out_file, node);

        case NODE_VAR:
            return assemb_var(out_file, node);

        case NODE_OPER:
            switch (node->value.oper)
            {
                case NODE_ADD:
                    return assemb_add(out_file, node);

                case NODE_SUB:
                    return assemb_sub(out_file, node);

                case NODE_MUL:
                    return assemb_mul(out_file, node);

                case NODE_DIV:
                    return assemb_div(out_file, node);
                
                case NODE_END:
                    return assemb_end(out_file, node);

                default:
                    return TREE_ERROR;
            }

        default:
            return TREE_ERROR;
    }
}

tree_error_t assemb_num(FILE* out_file, node_t* node)
{
    fprintf(out_file, "\tPUSH %lg\n", node->value.num);
    return TREE_SUCCESS;
}

tree_error_t assemb_add(FILE* out_file, node_t* node)
{
    if (assemb_node(out_file, node->left) == TREE_ERROR) return TREE_ERROR;
    if (assemb_node(out_file, node->right) == TREE_ERROR) return TREE_ERROR;

    fprintf(out_file, "\tADD\n");

    return TREE_SUCCESS;
}

tree_error_t assemb_sub(FILE* out_file, node_t* node)
{
    if (assemb_node(out_file, node->left) == TREE_ERROR) return TREE_ERROR;
    if (assemb_node(out_file, node->right) == TREE_ERROR) return TREE_ERROR;

    fprintf(out_file, "\tSUB\n");

    return TREE_SUCCESS;
}

tree_error_t assemb_mul(FILE* out_file, node_t* node)
{
    if (assemb_node(out_file, node->left) == TREE_ERROR) return TREE_ERROR;
    if (assemb_node(out_file, node->right) == TREE_ERROR) return TREE_ERROR;

    fprintf(out_file, "\tMUL\n");

    return TREE_SUCCESS;
}

tree_error_t assemb_div(FILE* out_file, node_t* node)
{
    if (assemb_node(out_file, node->left) == TREE_ERROR) return TREE_ERROR;
    if (assemb_node(out_file, node->right) == TREE_ERROR) return TREE_ERROR;

    fprintf(out_file, "\tDIV\n");

    return TREE_SUCCESS;
}

tree_error_t assemb_end(FILE* out_file, node_t* node)
{
    fprintf(out_file, "\tHLT\n");
    return TREE_SUCCESS;
}