#include "../HEADERS/Syntactic.h"

//TODO: обработка ошибок в tree
// TODO: DSL

// General ::=  Operation+ "Выйти из игры"  
tree_error_t General(tree_t* tree, tokens_t* tokens)         
{
    node_t* node = Try_Get_Operation(tree, tokens);
    node_t* token = tokens->data[tokens->ptr];

    while(!(token->type == NODE_OPER && token->value.oper == NODE_END))
    {

        if (token->type == NODE_OPER && token->value.oper == NODE_EOF)
        {
            Syntax_Error(tokens);
        }

        node_t* next = Try_Get_Operation(tree, tokens);

        node_t* seq = NULL;
        node_create_oper(tree, &seq, NODE_SEQ);
        seq->left = node;
        seq->right = next;
        node = seq;

        token = tokens->data[tokens->ptr];
    }

    node_destroy(tree, &tokens->data[tokens->ptr]);

    (tokens->ptr)++;
    tree->root = node;

    TREE_DUMP(tree);

    return TREE_SUCCESS;
}

// Operation ::=  Condition | Cycle | Assignment 
node_t* Try_Get_Operation(tree_t* tree, tokens_t* tokens)
{
    node_t* token = tokens->data[tokens->ptr];

    if (token->type == NODE_OPER && token->value.oper == NODE_COND)
    {
        return Try_Get_Condition(tree, tokens);
    }

    return Try_Get_Assignment(tree, tokens);
}

// Condition ::=  "Крысить" "?" Sum_Sub_Expression "?" { "куст" Operation* "куст" |
//                                                      "Тимимся" "куст" Operation* "куст"}
node_t* Try_Get_Condition(tree_t* tree, tokens_t* tokens)
{
    node_t* par_node = tokens->data[tokens->ptr];
    tokens->data[tokens->ptr] = NULL;
    (tokens->ptr)++;

    node_t* token = tokens->data[tokens->ptr];

    if (!(token->type == NODE_OPER && token->value.oper == NODE_QUEST))         // NOTE: ?
    {
        Syntax_Error(tokens);
    }
    node_destroy(tree, &tokens->data[tokens->ptr]);
    (tokens->ptr)++;

    node_t* node_1 = Try_Get_Sum_Sub_Expression(tree, tokens);                  // NOTE: условие
    token = tokens->data[tokens->ptr];

    if (!(token->type == NODE_OPER && token->value.oper == NODE_QUEST))         // NOTE:  ?
    {
        Syntax_Error(tokens);
    }
    node_destroy(tree, &tokens->data[tokens->ptr]);
    (tokens->ptr)++;

    token = tokens->data[tokens->ptr];
    if (!(token->type == NODE_OPER && token->value.oper == NODE_BUSH))          // NOTE: куст
    {
        Syntax_Error(tokens);
    }
    node_destroy(tree, &tokens->data[tokens->ptr]);
    (tokens->ptr)++;

    node_t* node_2 = NULL;
    token = tokens->data[tokens->ptr];

    while (!(token->type == NODE_OPER && token->value.oper == NODE_BUSH)) 
    {
        if (token->type == NODE_OPER && token->value.oper == NODE_EOF) 
        {
            Syntax_Error(tokens);
        }

        node_t* next = Try_Get_Operation(tree, tokens);          // NOTE: действие 

        if (node_2 == NULL) 
        {
            node_2 = next;
        }

        else 
        {
            node_t* seq = NULL;
            node_create_oper(tree, &seq, NODE_SEQ);
            seq->left = node_2;
            seq->right = next;
            node_2 = seq;
        }

        token = tokens->data[tokens->ptr];
    }

    node_destroy(tree, &tokens->data[tokens->ptr]);             // NOTE: куст  
    (tokens->ptr)++;

    par_node->left = node_1;
    par_node->right = node_2;
    return par_node;
}


// Assignment  ::=  Variable "купил пассивку" Sum_Sub_Expression
node_t* Try_Get_Assignment(tree_t* tree, tokens_t* tokens)
{
    node_t* node_1 = Try_Get_Variable(tree, tokens);                            // NOTE: переменная 
    node_t* token = tokens->data[tokens->ptr];

    if (!(token->type == NODE_OPER && token->value.oper == NODE_ASSIGN))        // NOTE: купил пассивку
    {
        Syntax_Error(tokens);
    }

    node_t* par_node = token;
    tokens->data[tokens->ptr] = NULL;
    (tokens->ptr)++;

    node_t* node_2 = Try_Get_Sum_Sub_Expression(tree, tokens);                  // NOTE: выражение, которое присваивается

    par_node->left = node_1;
    par_node->right = node_2;

    return par_node;
}

// NOTE: функция обрабатывает переменныe
node_t* Try_Get_Variable(tree_t* tree, tokens_t* tokens)
{
    node_t* node = tokens->data[tokens->ptr];
    if (node->type != NODE_VAR)
    {
        Syntax_Error(tokens);
    }

    tokens->data[tokens->ptr] = NULL;
    (tokens->ptr)++;

    return node;
}

// NOTE: Функция обрабатывает числа 
node_t* Try_Get_Number(tree_t* tree, tokens_t* tokens)
{
    node_t* node = tokens->data[tokens->ptr];
    if (node->type != NODE_NUM)
    {
        Syntax_Error(tokens);
    }

    tokens->data[tokens->ptr] = NULL;
    (tokens->ptr)++;

    return node;
}

// Sum_Sub_Expression ::= Mul_Div_Expression { ("+" | "-") Mul_Div_Expression }
node_t* Try_Get_Sum_Sub_Expression(tree_t* tree, tokens_t* tokens)
{
    node_t* node_1 = Try_Get_Mul_Div_Expression(tree, tokens);              // NOTE: первое слагаемое
    node_t* token = tokens->data[tokens->ptr];

    while (token->type == NODE_OPER && (token->value.oper == NODE_ADD || token->value.oper == NODE_SUB))
    {
        node_t* par_node = token;                                           // NOTE: + или -
        tokens->data[tokens->ptr] = NULL;
        (tokens->ptr)++;

        node_t* node_2 = Try_Get_Mul_Div_Expression(tree, tokens);          // NOTE: второе слагаемое 
        par_node->left = node_1;
        par_node->right = node_2;
        node_1 = par_node;

        token = tokens->data[tokens->ptr];
    }

    return node_1;
}

// Mul_Div_Expression ::=  Bracket_Expression { ("*" | "/") Bracket_Expression }
node_t* Try_Get_Mul_Div_Expression(tree_t* tree, tokens_t* tokens)
{
    node_t* node_1 = Try_Get_Bracket_Expression(tree, tokens);          // NOTE: первый множитель
    node_t* token = tokens->data[tokens->ptr];

    while (token->type == NODE_OPER && (token->value.oper == NODE_MUL || token->value.oper == NODE_DIV))
    {
        node_t* par_node = token;                                       // NOTE: * или /
        tokens->data[tokens->ptr] = NULL;
        (tokens->ptr)++;

        node_t* node_2 = Try_Get_Bracket_Expression(tree, tokens);      // NOTE: второй множитель

        par_node->left = node_1;
        par_node->right = node_2;
        node_1 = par_node;

        token = tokens->data[tokens->ptr];
    }

    return node_1;
}

// Bracket_Expression ::=  "(" Sum_Sub_Expression ")" | Number | Variable | Function
node_t* Try_Get_Bracket_Expression(tree_t* tree, tokens_t* tokens)
{
    node_t* token = tokens->data[tokens->ptr];

    if (token->type == NODE_OPER && token->value.oper == NODE_LBR)
    {
        node_destroy(tree, &tokens->data[tokens->ptr]);                 //NOTE: (
        (tokens->ptr)++;

        node_t* node = Try_Get_Sum_Sub_Expression(tree, tokens);        // NOTE: выражение 
        token = tokens->data[tokens->ptr];
        if (!(token->type == NODE_OPER && token->value.oper == NODE_RBR))
        {
            Syntax_Error(tokens);
        }
        node_destroy(tree, &tokens->data[tokens->ptr]);                 // NOTE: )
        (tokens->ptr)++;
        
        return node;
    }

    else if (token->type == NODE_NUM)
    {
        return Try_Get_Number(tree, tokens);
    }

    else if (is_unary_oper(token))
    {
        return Try_Get_Function(tree, tokens);
    }

    else 
    {
        return Try_Get_Variable(tree, tokens);
    }

}

// NOTE: Function ::= ("ln" | "sin" | ...) "(" Sum_Sub_Expression ")"
node_t* Try_Get_Function(tree_t* tree, tokens_t* tokens)
{
    node_t* node = tokens->data[tokens->ptr];                   // NOTE: функция типа sin cos 
    tokens->data[tokens->ptr] = NULL;
    (tokens->ptr)++;

    node_t* token = tokens->data[tokens->ptr];
    if (!(token->type == NODE_OPER && token->value.oper == NODE_LBR))
    {
        Syntax_Error(tokens);
    }
    node_destroy(tree, &tokens->data[tokens->ptr]);             // NOTE: (
    (tokens->ptr)++;

    node->left = Try_Get_Sum_Sub_Expression(tree, tokens);      // NOTE: аргумент функции

    token = tokens->data[tokens->ptr];
    if (!(token->type == NODE_OPER && token->value.oper == NODE_RBR))
    {
        Syntax_Error(tokens);
    }
    node_destroy(tree, &tokens->data[tokens->ptr]);             // NOTE: )
    (tokens->ptr)++;

    return node;
}

node_t* Syntax_Error(tokens_t* tokens)
{
    printf("Syntax error! Last token number: %zu\n", tokens->ptr);
    print_node_value_dot(stdout, tokens->data[tokens->ptr]);
    printf("\n");

    exit(1);
}

