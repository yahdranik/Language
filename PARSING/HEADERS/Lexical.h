#ifndef LEXICAL_H
#define LEXICAL_H

#include <stdlib.h>
#include <string.h>
#include <iostream>

#include "../../BIN_TREE/HEADERS/Tree_Common.h"
#include "../../BIN_TREE/HEADERS/Tree_Init_Ops.h"
#include "../../BIN_TREE/HEADERS/Tree_Fill_Ops.h"
#include "../../BIN_TREE/HEADERS/Tree_Print_Ops.h"

#include "Parsing_Common.h"

const size_t INIT_TOKENS_SIZE = 256;
const size_t COUNT_GET_LONG_OPER_FUNCS = 6;
const size_t COUNT_KEYWORD_TOKENS = 18;
const node_ops keyword_tokens[] = {NODE_COND, NODE_ELSE, NODE_ASSIGN, NODE_BUSH, NODE_END, NODE_WHILE, NODE_START, 
                                   NODE_LEAVE, NODE_BREAK, NODE_DEF_FUNC, NODE_RET, NODE_PRINT, NODE_ABOVE, NODE_BELOW,
                                   NODE_E_ABOVE, NODE_E_BELOW, NODE_EQUAL, NODE_NOT_EQUAL};

tree_error_t tokens_init(tree_t* tree, tokens_t* tokens);
tree_error_t tokens_push(tree_t* tree, tokens_t* tokens, node_t* node);
void destroy_tokens(tree_t* tree, tokens_t* tokens);
node_t* try_get_token(tree_t* tree, char** pointer);
node_t* try_get_long_oper(tree_t* tree, char** pointer);
tree_error_t lex(tree_t* tree, tokens_t* tokens, char* buffer);
void print_tokens(tokens_t* tokens);
void lexical_error(tree_t* tree, char* pointer);
tree_error_t skip_spaces_and_comments(char** pointer);
bool is_identifier_char(char symbol);

node_t* get_oper_brawler(tree_t* tree, char** pointer);
node_t* get_nums(tree_t* tree, char** pointer);
node_t* get_vars(tree_t* tree, char** pointer);
node_t* get_identifier(tree_t* tree, char** pointer);
node_t* get_oper_unary_funcs(tree_t* tree, char** pointer);
node_t* get_oper_keywords(tree_t* tree, char** pointer);

#endif