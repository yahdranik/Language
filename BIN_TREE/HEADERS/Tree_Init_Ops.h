#ifndef TREE_INIT_OPS
#define TREE_INIT_OPS

#include "Tree_Common.h"

// PROTOTYPES ------------------------------------------------------------------

tree_error_t tree_init(tree_t* tree);
tree_error_t node_init_num(tree_t* tree, node_t* node, double value);
tree_error_t node_init_var(tree_t* tree, node_t* node, const char* value);
tree_error_t node_init_oper(tree_t* tree, node_t* node, node_ops value);

tree_error_t node_create_num(tree_t* tree, node_t** node, double value);
tree_error_t node_create_var(tree_t* tree, node_t** node, const char* value);
tree_error_t node_create_oper(tree_t* tree, node_t** node, node_ops value);

tree_error_t node_destroy(tree_t* tree, node_t** node);
tree_error_t tree_destroy(tree_t* tree);
char* copy_string(const char* source);
bool is_unary_oper(node_t* node);

#endif