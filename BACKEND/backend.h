#ifndef BACKEND_H
#define BACKEND_H

#include "../BIN_TREE/HEADERS/Tree_Common.h"

tree_error_t assembler_tree(tree_t* tree, const char* file_name);
tree_error_t assemb_node(FILE* out_file, node_t* node);
tree_error_t assemb_num(FILE* out_file, node_t* node);
tree_error_t assemb_var(FILE* out_file, node_t* node);
tree_error_t assemb_add(FILE* out_file, node_t* node);
tree_error_t assemb_sub(FILE* out_file, node_t* node);
tree_error_t assemb_mul(FILE* out_file, node_t* node);
tree_error_t assemb_div(FILE* out_file, node_t* node);
tree_error_t assemb_end(FILE* out_file, node_t* node);

#endif