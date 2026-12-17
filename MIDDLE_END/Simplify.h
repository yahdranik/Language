#ifndef SIMPLIFY_H
#define SIMPLIFY_H

#include "../BIN_TREE/HEADERS/Tree_Common.h"
#include <math.h>

const size_t COUNT_SIMP_COMANDS = 5;

tree_error_t simplify_tree(tree_t* tree, tree_t* simp_tree);
tree_error_t simplify_nodes(tree_t* tree, node_t** node);
tree_error_t get_simplify_node(tree_t* tree, node_t** node);
tree_error_t simplify_consts(tree_t* tree, node_t** node);
tree_error_t simplify_neutral(tree_t* tree, node_t** node);
tree_error_t node_to_child(tree_t* tree, node_t** node, node_t** child);
tree_error_t node_to_num(tree_t* tree, node_t** node, double value);
bool is_num_value(node_t* node, double value);

#endif