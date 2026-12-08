#include "../HEADERS/Tree_Init_Ops.h"


char* copy_string(const char* source)
{
    if (source == NULL) return NULL;

    size_t len = strlen(source);

    char* copy = (char*) calloc(len + 1, sizeof(char));

    if (copy == NULL) return NULL;

    memcpy(copy, source, len);

    return copy;
}


tree_error_t tree_init(tree_t* tree)
{
    if (tree == NULL) return TREE_ERROR;

    #ifdef DEBUG
    tree->error = TREE_OK;
    #endif

    tree->root = NULL;

    return TREE_SUCCESS;
}


tree_error_t node_init_num(tree_t* tree, node_t* node, double value)
{
    if (tree == NULL) return TREE_ERROR;

    if (node == NULL)
    {
        #ifdef DEBUG
        tree->error |= TREE_NODE_NULL_ADRESS;
        #endif

        return TREE_ERROR;
    }

    node->type = NODE_NUM;
    node->value.num = value;

    node->parent = NULL;
    node->left  = NULL;
    node->right = NULL;

    return TREE_SUCCESS;
}


tree_error_t node_init_var(tree_t* tree, node_t* node, const char* value)
{
    if (tree == NULL) return TREE_ERROR;

    if (node == NULL || value == NULL)
    {
        #ifdef DEBUG
        tree->error |= TREE_NULL_VALUE_ADRESS;
        #endif

        return TREE_ERROR;
    }

    node->value.str = copy_string(value);

    if (node->value.str == NULL)
    {
        #ifdef DEBUG
        tree->error |= TREE_NOT_MEMORY;
        #endif

        return TREE_ERROR;
    }

    node->type = NODE_VAR;

    node->parent = NULL;
    node->left  = NULL;
    node->right = NULL;

    return TREE_SUCCESS;
}


tree_error_t node_init_oper(tree_t* tree, node_t* node, node_ops value)
{
    if (tree == NULL) return TREE_ERROR;

    if (node == NULL)
    {
        #ifdef DEBUG
        tree->error |= TREE_NODE_NULL_ADRESS;
        #endif

        return TREE_ERROR;
    }

    node->type = NODE_OPER;
    node->value.oper = value;

    node->parent = NULL;
    node->left  = NULL;
    node->right = NULL;

    return TREE_SUCCESS;
}


tree_error_t node_create_num(tree_t* tree, node_t** node, double value)
{
    if (tree == NULL) return TREE_ERROR;

    if (node == NULL)
    {
        #ifdef DEBUG
        tree->error |= TREE_NODE_NULL_ADRESS;
        #endif

        return TREE_ERROR;
    }

    *node = (node_t*) calloc(1, sizeof(node_t));

    if (*node == NULL)
    {
        #ifdef DEBUG
        tree->error |= TREE_NOT_MEMORY;
        #endif

        return TREE_ERROR;
    }

    tree_error_t res_init_node = node_init_num(tree, *node, value);

    if (res_init_node == TREE_ERROR)
    {
        free(*node);
        *node = NULL;

        return TREE_ERROR;
    }

    return TREE_SUCCESS;
}


tree_error_t node_create_var(tree_t* tree, node_t** node, const char* value)
{
    if (tree == NULL) return TREE_ERROR;

    if (node == NULL)
    {
        #ifdef DEBUG
        tree->error |= TREE_NODE_NULL_ADRESS;
        #endif

        return TREE_ERROR;
    }

    *node = (node_t*) calloc(1, sizeof(node_t));

    if (*node == NULL)
    {
        #ifdef DEBUG
        tree->error |= TREE_NOT_MEMORY;
        #endif

        return TREE_ERROR;
    }

    tree_error_t res_init_node = node_init_var(tree, *node, value);

    if (res_init_node == TREE_ERROR)
    {
        free(*node);
        *node = NULL;

        return TREE_ERROR;
    }

    return TREE_SUCCESS;
}


tree_error_t node_create_oper(tree_t* tree, node_t** node, node_ops value)
{
    if (tree == NULL) return TREE_ERROR;

    if (node == NULL)
    {
        #ifdef DEBUG
        tree->error |= TREE_NODE_NULL_ADRESS;
        #endif

        return TREE_ERROR;
    }

    *node = (node_t*) calloc(1, sizeof(node_t));

    if (*node == NULL)
    {
        #ifdef DEBUG
        tree->error |= TREE_NOT_MEMORY;
        #endif

        return TREE_ERROR;
    }

    tree_error_t res_init_node = node_init_oper(tree, *node, value);

    if (res_init_node == TREE_ERROR)
    {
        free(*node);
        *node = NULL;

        return TREE_ERROR;
    }

    return TREE_SUCCESS;
}


tree_error_t node_destroy(tree_t* tree, node_t** node)
{
    if (tree == NULL) return TREE_ERROR;

    if (node == NULL)
    {
        #ifdef DEBUG
        tree->error |= TREE_NODE_NULL_ADRESS;
        #endif

        return TREE_ERROR;
    }

    if (*node == NULL)
    {
        return TREE_SUCCESS;
    }

    tree_error_t res_left_destroy = node_destroy(tree, &(*node)->left);
    tree_error_t res_right_destroy = node_destroy(tree, &(*node)->right);

    if ((*node)->type == NODE_VAR)
    {
        free((*node)->value.str);
        (*node)->value.str = NULL;
    }

    free(*node);
    *node = NULL;

    if (res_left_destroy == TREE_ERROR || res_right_destroy == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    return TREE_SUCCESS;
}


tree_error_t tree_destroy(tree_t* tree)
{
    if (tree == NULL) return TREE_ERROR;

    tree_error_t res_root_dest = node_destroy(tree, &tree->root);

    if (res_root_dest == TREE_ERROR) return TREE_ERROR;

    return TREE_SUCCESS;
}

bool is_unary_oper(node_t* node)
{
    return node != NULL && node->type == NODE_OPER && node->value.oper != NODE_LOG
           && (size_t) node->value.oper >= COUNT_BINARY_OPERS;
}