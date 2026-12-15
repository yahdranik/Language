#ifndef TREE_PRINT_OPS_H
#define TREE_PRINT_OPS_H

#include "Tree_Common.h"
#include "oper_with_str.h"

#define OUTPUT_TEST_FILE "OUTPUT/out_tree.txt"
#define LOG_FILE  "OUTPUT/LOGS/tree_logs.log"
#define DOT_FILE  "OUTPUT/tree_graphiz.dot"
#define HTML_FILE "OUTPUT/graph_tree_dump.html"

#define TREE_DUMP(tree) do {                                            \
    FILE* html = fopen("OUTPUT/LOGS/dump_html.html", "a");                 \
    tree_dump(html, tree, __FILE__, __FUNCTION__, __LINE__);            \
    if (html != NULL) fclose(html);                                     \
} while(0)  

tree_error_t print_tree(FILE* file, tree_t* tree);
tree_error_t print_node(FILE* file, tree_t* tree, node_t* node, size_t deep);

void tree_dump(FILE* html, tree_t* tree, const char* file_name, const char* func_name, int line);
void create_tree_dot_file(FILE* dot, tree_t* tree);
void create_nodes_dot_file(FILE* dot, node_t* node);
void print_nodes_into_logs(FILE* log, node_t* node);

const char* get_oper_string(node_ops oper);
const char* get_node_type_string(node_t* node);
tree_error_t print_node_value(FILE* file, node_t* node);
void print_node_value_dot(FILE* file, node_t* node);

#endif