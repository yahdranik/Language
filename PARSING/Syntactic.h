
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>

#include "../BIN_TREE/HEADERS/Tree_Common.h"
#include "../BIN_TREE/HEADERS/Tree_Init_Ops.h"
#include "../BIN_TREE/HEADERS/Tree_Fill_Ops.h"
#include "../BIN_TREE/HEADERS/Tree_Print_Ops.h"

#include "Parsing_Common.h"

node_t* General(tree_t* tree, );
node_t* Try_Get_Number(tree_t* tree, tokens_t* tokens);
node_t* Try_Get_Sum_Sub_Expression(tree_t* tree, tokens_t* tokens);
node_t* Try_Get_Mul_Div_Expression(tree_t* tree, tokens_t* tokens);
node_t* Try_Get_Bracket_Expression(tree_t* tree, tokens_t* tokens);
node_t* Try_Get_Operation(tree_t* tree, tokens_t* tokens);
node_t* Try_Get_Condition(tree_t* tree, tokens_t* tokens);
node_t* Try_Get_Assignment(tree_t* tree, tokens_t* tokens);
node_t* Try_Get_Variable(tree_t* tree, tokens_t* tokens);
node_t* Try_Get_Function(tree_t* tree, tokens_t* tokens);

bool is_correct_var_name(const char* variable);

void Syntax_Error(tokens_t* tokens);
