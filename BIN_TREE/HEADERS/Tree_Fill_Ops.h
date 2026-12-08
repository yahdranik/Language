#ifndef TREE_FILL_OPS_H
#define TREE_FILL_OPS_H

#include <sys/types.h>
#include "Tree_Common.h"
#include "Tree_Init_Ops.h"
#include "oper_with_file.h"

#define INPUT_TEST_FILE "INPUT/init_tree.txt"
#define UNVALIBLE_FILE_SIZE (-1)

ssize_t get_file_size(const char* name);
tree_error_t read_from_file(FILE* file, tree_t* tree, char** buffer, const char* file_name);
tree_error_t fill_tree(FILE* file, tree_t* tree, const char* file_name);

void skip_spaces(char** position);
tree_error_t pref_expect_char(tree_t* tree, char** position, char expected);
tree_error_t read_string(tree_t* tree, char** position, char** out);
tree_error_t pref_read_node(tree_t* tree, node_t** node, char** position);
tree_error_t create_node_from_string(tree_t* tree, node_t** node, const char* str);

void set_parents(node_t* node, node_t* parent);
tree_error_t tree_set_parents(tree_t* tree);

#endif