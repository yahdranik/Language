
#include "Simplify.h"
#include "../BIN_TREE/HEADERS/Tree_Fill_Ops.h"

tree_error_t simplify_tree(tree_t* tree, tree_t* simp_tree)
{
    if (tree == NULL || simp_tree == NULL)
    {
        return TREE_ERROR;
    }

    if (simplify_nodes(simp_tree, &simp_tree->root) == TREE_ERROR)
    {
        simp_tree->error |= TREE_SIMPLIFY_FAIL;
        return TREE_ERROR;
    }

    tree_set_parents(simp_tree);

    return TREE_SUCCESS;
}

tree_error_t simplify_nodes(tree_t* tree, node_t** node)
{
    if (tree == NULL || node == NULL) 
    {
        return TREE_ERROR;
    }
    if (*node == NULL) return TREE_SUCCESS;

    if ((*node)->type != NODE_OPER)
    {
        return TREE_SUCCESS;
    }

    if (simplify_nodes(tree, &(*node)->left) == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    if (simplify_nodes(tree, &(*node)->right) == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    return get_simplify_node(tree, node);
}

tree_error_t get_simplify_node(tree_t* tree, node_t** node)
{
    if (tree == NULL || node == NULL || *node == NULL)
    {
        return TREE_ERROR;
    }

    if ((*node)->value.oper >= COUNT_SIMP_COMANDS)
    {
        return TREE_SUCCESS;
    }

    if ((*node)->left == NULL || (*node)->right == NULL)
    {
        return TREE_SUCCESS;
    }

    if ((*node)->left->type == NODE_NUM && (*node)->right->type == NODE_NUM)
    {
        return simplify_consts(tree, node);
    }

    return simplify_neutral(tree, node);
}

tree_error_t simplify_consts(tree_t* tree, node_t** node)
{
    double left_value = (*node)->left->value.num;
    double right_value = (*node)->right->value.num;
    double result = 0;

    switch ((*node)->value.oper)
    {
        case NODE_ADD:
            result = left_value + right_value;
            break;

        case NODE_SUB:
            result = left_value - right_value;
            break;

        case NODE_MUL:
            result = left_value * right_value;
            break;

        case NODE_DIV:
            if (right_value == 0) 
            {
                return TREE_SUCCESS;
            }
            result = left_value / right_value;
            break;

        case NODE_DEG:
            result = pow(left_value, right_value);
            break;

        default:
            return TREE_SUCCESS;
    }

    return node_to_num(tree, node, result);
}

tree_error_t simplify_neutral(tree_t* tree, node_t** node)
{
    node_t* left = (*node)->left;
    node_t* right = (*node)->right;

    switch ((*node)->value.oper)
    {
        case NODE_ADD:
            if (is_num_value(left, 0))
            {
                return node_to_child(tree, node, &(*node)->right);
            }
            if (is_num_value(right, 0))
            {
                return node_to_child(tree, node, &(*node)->left);
            }
            break;

        case NODE_SUB:
            if (is_num_value(right, 0))
            {
                return node_to_child(tree, node, &(*node)->left);
            }
            break;

        case NODE_MUL:
            if (is_num_value(left, 0) || is_num_value(right, 0))
            {
                return node_to_num(tree, node, 0);
            }
            else if (is_num_value(left, 1))
            {
                return node_to_child(tree, node, &(*node)->right);
            }
            else if (is_num_value(right, 1))
            {
                return node_to_child(tree, node, &(*node)->left);
            }
            break;

        case NODE_DIV:
            if (is_num_value(left, 0) && !is_num_value(right, 0))
            {
                return node_to_num(tree, node, 0);
            }
            if (is_num_value(right, 1))
            {
                return node_to_child(tree, node, &(*node)->left);
            }
            break;

        case NODE_DEG:
            if (is_num_value(right, 0) || is_num_value(left, 1))
            {
                return node_to_num(tree, node, 1);
            }
            else if (is_num_value(right, 1))
            {
                return node_to_child(tree, node, &(*node)->left);
            }
            break;

        default:
            break;
    }

    return TREE_SUCCESS;
}

tree_error_t node_to_child(tree_t* tree, node_t** node, node_t** child)
{
    if (tree == NULL || node == NULL || *node == NULL || child == NULL || *child == NULL)
    {
        return TREE_ERROR;
    }

    node_t* temp = *child;
    *child = NULL;

    if (node_destroy(tree, node) == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    *node = temp;

    return TREE_SUCCESS;
}

bool is_num_value(node_t* node, double value)
{
    if (node == NULL || node->type != NODE_NUM) return false;

    return fabs(node->value.num - value) < 1e-9;
}

tree_error_t node_to_num(tree_t* tree, node_t** node, double value)
{
    if (tree == NULL || node == NULL || *node == NULL)
    {
        return TREE_ERROR;
    }

    node_t* new_node = NULL;

    if (node_create_num(tree, &new_node, value) == TREE_ERROR)
    {
        tree->error |= TREE_NODE_NOT_CREATE;
        return TREE_ERROR;
    }

    if (node_destroy(tree, node) == TREE_ERROR)
    {
        node_destroy(tree, &new_node);
        return TREE_ERROR;
    }

    *node = new_node;

    return TREE_SUCCESS;
}
