
#ifndef BACKEND_H
#define BACKEND_H

#include "../BIN_TREE/HEADERS/Tree_Common.h"

struct backend_t
{
    tree_t* tree;
    FILE* out_file;

    size_t next_ram_address;
    size_t label_counter;
    size_t next_scope_index;

    size_t* next_frame_offsets;

    size_t* cycle_end_labels;
    size_t cycle_depth;
};

tree_error_t assembler_tree(tree_t* tree, const char* file_name);

tree_error_t assemb_node(backend_t* backend, node_t* node);
tree_error_t assemb_num(backend_t* backend, node_t* node);
tree_error_t assemb_var(backend_t* backend, node_t* node);
tree_error_t assemb_add(backend_t* backend, node_t* node);
tree_error_t assemb_sub(backend_t* backend, node_t* node);
tree_error_t assemb_mul(backend_t* backend, node_t* node);
tree_error_t assemb_div(backend_t* backend, node_t* node);
tree_error_t assemb_deg(backend_t* backend, node_t* node);
tree_error_t assemb_seq(backend_t* backend, node_t* node);
tree_error_t assemb_assign(backend_t* backend, node_t* node);
tree_error_t assemb_condition_body(backend_t* backend, node_t* body);
tree_error_t assemb_cond(backend_t* backend, node_t* node);
tree_error_t assemb_cycle(backend_t* backend, node_t* node);
tree_error_t assemb_break(backend_t* backend, node_t* node);
scope_id_t get_next_cycle_scope(backend_t* backend);
tree_error_t assemb_print(backend_t* backend, node_t* node);
tree_error_t assemb_end(backend_t* backend, node_t* node);
tree_error_t assemb_ret(backend_t* backend, node_t* node);
scope_id_t get_next_condition_scope(backend_t* backend);
scope_id_t get_varible_function_scope(backend_t* backend);
variable_t* get_variable(backend_t* backend, const char* name);
tree_error_t assign_variable_offset(backend_t* backend, variable_t* variable);
tree_error_t assign_all_variable_offsets(backend_t* backend);

#endif
