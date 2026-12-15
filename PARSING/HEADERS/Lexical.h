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
const size_t COUNT_KEYWORD_TOKENS = 4;
const node_ops keyword_tokens[] = {NODE_COND, NODE_ASSIGN, NODE_BUSH, NODE_END};

tree_error_t tokens_init(tree_t* tree, tokens_t* tokens);
tree_error_t tokens_push(tree_t* tree, tokens_t* tokens, node_t* node);
void destroy_tokens(tree_t* tree, tokens_t* tokens);
node_t* try_get_token(tree_t* tree, char** pointer);
node_t* try_get_long_oper(tree_t* tree, char** pointer);
tree_error_t lex(tree_t* tree, tokens_t* tokens, char* buffer);
void print_tokens(tokens_t* tokens);
void lexical_error(char* pointer);

#endif