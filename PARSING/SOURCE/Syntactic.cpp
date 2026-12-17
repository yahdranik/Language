#include "../HEADERS/Syntactic.h"
#include "../HEADERS/Semantic.h"

// General ::= {Definition_Function | Operation}+ "Выйти из бравла" 
tree_error_t General(tree_t* tree, tokens_t* tokens)
{
    if (tree == NULL || tokens == NULL || tokens->data == NULL) return TREE_ERROR;

    node_t* node = NULL;
    node_t* token = tokens->data[tokens->ptr];

    if (token == NULL) return TREE_ERROR;
    if (token->type == NODE_OPER && token->value.oper == NODE_DEF_FUNC)
    {
        node = Try_Get_Definition_Function(tree, tokens);
    }
    else
    {
        node = Try_Get_Operation(tree, tokens);
    }
    if (node == NULL) return TREE_ERROR;

    token = tokens->data[tokens->ptr];
    while (!(token->type == NODE_OPER && token->value.oper == NODE_END))
    {
        if (token == NULL)
            return TREE_ERROR;

        if (token->type == NODE_OPER && token->value.oper == NODE_EOF)
        {
            Syntax_Error(tree, tokens);
            return TREE_ERROR;
        }

        node_t* next = NULL;
        if (token->type == NODE_OPER && token->value.oper == NODE_DEF_FUNC)
        {
            next = Try_Get_Definition_Function(tree, tokens);
        }
        else
        {
            next = Try_Get_Operation(tree, tokens);
        }

        if (next == NULL)
            return TREE_ERROR;

        if (node == NULL)
        {
            node = next;
        }
        else
        {
            node_t* seq = NULL;

            if (node_create_oper(tree, &seq, NODE_SEQ) == TREE_ERROR)
            {
                tree->error |= TREE_NODE_CREATE_FAIL;
                return TREE_ERROR;
            }

            seq->left = node;
            seq->right = next;
            node = seq;
        }

        token = tokens->data[tokens->ptr];
    }
    if (token == NULL) return TREE_ERROR;

    node_t* end_node = tokens->data[tokens->ptr];
    tokens->data[tokens->ptr] = NULL;
    tokens->ptr++;

    node_t* seq = NULL;
    if (node_create_oper(tree, &seq, NODE_SEQ) == TREE_ERROR)
    {
        tree->error |= TREE_NODE_CREATE_FAIL;
        node_destroy(tree, &end_node);
        return TREE_ERROR;
    }

    seq->left = node;
    seq->right = end_node;
    tree->root = seq;

    TREE_DUMP(tree);

    return TREE_SUCCESS;
}

// Operation ::=  Condition | Cycle | Break | Return | Print | Call_Function | Assignment
node_t* Try_Get_Operation(tree_t* tree, tokens_t* tokens)
{
    node_t* token = tokens->data[tokens->ptr];

    if (token->type == NODE_OPER)
    {
        switch (token->value.oper)
        {
            case NODE_COND:
                return Try_Get_Condition(tree, tokens);

            case NODE_WHILE:
                return Try_Get_Cycle(tree, tokens);

            case NODE_BREAK:
                return Try_Get_Break(tree, tokens);

            case NODE_RET:
                return Try_Get_Return(tree, tokens);

            case NODE_PRINT:
                return Try_Get_Print(tree, tokens);

            default:
                break;
        }
    }

    if (token->type == NODE_VAR)
    {
        node_t* next_token = tokens->data[tokens->ptr + 1];

        if (next_token->type == NODE_OPER && next_token->value.oper == NODE_BRAWLER)
        {
            return Try_Get_Call_Function(tree, tokens);
        }
    }

    return Try_Get_Assignment(tree, tokens);
}


// Definition_Function ::= "создать режим" Identifier "бойцы" Variable* "куст" Operation* "куст"
node_t* Try_Get_Definition_Function(tree_t* tree, tokens_t* tokens)
{
    node_t* par_node = tokens->data[tokens->ptr]; 
    tokens->data[tokens->ptr] = NULL;
    (tokens->ptr)++;

    node_t* node_1 = Try_Get_Variable(tree, tokens);
    node_t* token = tokens->data[tokens->ptr];

    if (!(token->type == NODE_OPER && token->value.oper == NODE_BRAWLER))
    {
        return Syntax_Error(tree, tokens);
    }
    node_destroy(tree, &tokens->data[tokens->ptr]);
    (tokens->ptr)++;

    SEMANTIC_ENTER_SCOPE(&tree->scope_table, SCOPE_FUNCTION);
    
    node_t* node_2 = NULL;
    token = tokens->data[tokens->ptr];           

    while(!(token->type == NODE_OPER && token->value.oper == NODE_BUSH)) 
    {
        if (token->type == NODE_OPER && token->value.oper == NODE_EOF)
        {
            return Syntax_Error(tree, tokens);
        }

        node_t* next = Try_Get_Variable(tree, tokens);
        SEMANTIC_PUT_VAR(&tree->scope_table, next->value.str);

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

    node_destroy(tree, &tokens->data[tokens->ptr]);         // NOTE: куст
    (tokens->ptr)++;

    node_t* node_3 = NULL;
    token = tokens->data[tokens->ptr];

    while(!(token->type == NODE_OPER && token->value.oper == NODE_BUSH))
    {
        if (token->type == NODE_OPER && token->value.oper == NODE_EOF)
        {
            return Syntax_Error(tree, tokens);
        }

        node_t* next = Try_Get_Operation(tree, tokens);

        if (node_3 == NULL)
        {
            node_3 = next;
        }
        else 
        {
            node_t* seq = NULL;
            node_create_oper(tree, &seq, NODE_SEQ);
            seq->left = node_3;
            seq->right = next;
            node_3 = seq;
        }

        token = tokens->data[tokens->ptr];
    }
    node_destroy(tree, &tokens->data[tokens->ptr]);             // NOTE: куст
    (tokens->ptr)++;

    node_t* params_and_body = NULL;
    node_create_oper(tree, &params_and_body, NODE_SEQ);

    params_and_body->left = node_2;
    params_and_body->right = node_3;

    par_node->left = node_1;
    par_node->right = params_and_body;

    SEMANTIC_LEAVE_SCOPE(&tree->scope_table);
    return par_node;
}


// Condition ::=  "Крысить" "?" Sum_Sub_Expression "?" { "куст" Operation* "куст" | "Тимимся" "куст" Operation* "куст"}
node_t* Try_Get_Condition(tree_t* tree, tokens_t* tokens)
{
    node_t* par_node = tokens->data[tokens->ptr];
    tokens->data[tokens->ptr] = NULL;
    (tokens->ptr)++;

    node_t* token = tokens->data[tokens->ptr];

    if (!(token->type == NODE_OPER && token->value.oper == NODE_QUEST))       
    {
        return Syntax_Error(tree, tokens);
    }
    node_destroy(tree, &tokens->data[tokens->ptr]);
    (tokens->ptr)++;

    node_t* node_1 = Try_Get_Comparison_Expression(tree, tokens);          
    token = tokens->data[tokens->ptr];

    if (!(token->type == NODE_OPER && token->value.oper == NODE_QUEST))    
    {
        return Syntax_Error(tree, tokens);
    }
    node_destroy(tree, &tokens->data[tokens->ptr]);
    (tokens->ptr)++;

    token = tokens->data[tokens->ptr];
    if (!(token->type == NODE_OPER && token->value.oper == NODE_BUSH))    
    {
        return Syntax_Error(tree, tokens);
    }
    node_destroy(tree, &tokens->data[tokens->ptr]);
    (tokens->ptr)++;

    SEMANTIC_ENTER_SCOPE(&tree->scope_table, SCOPE_CONDITION);

    node_t* node_2 = NULL;
    token = tokens->data[tokens->ptr];

    while (!(token->type == NODE_OPER && token->value.oper == NODE_BUSH)) 
    {
        if (token->type == NODE_OPER && token->value.oper == NODE_EOF) 
        {
            return Syntax_Error(tree, tokens);
        }

        node_t* next = Try_Get_Operation(tree, tokens);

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
    node_destroy(tree, &tokens->data[tokens->ptr]);      
    (tokens->ptr)++;

    SEMANTIC_LEAVE_SCOPE(&tree->scope_table);

    token = tokens->data[tokens->ptr];

    if (token->type == NODE_OPER && token->value.oper == NODE_ELSE)
    {
        node_t* else_node = token;
        tokens->data[tokens->ptr] = NULL;
        (tokens->ptr)++;

        token = tokens->data[tokens->ptr];

        if (!(token->type == NODE_OPER && token->value.oper == NODE_BUSH))  
        {
            return Syntax_Error(tree, tokens);
        }

        node_destroy(tree, &tokens->data[tokens->ptr]);
        (tokens->ptr)++;

        SEMANTIC_ENTER_SCOPE(&tree->scope_table, SCOPE_CONDITION);

        node_t* node_3 = NULL;
        token = tokens->data[tokens->ptr];

        while (!(token->type == NODE_OPER && token->value.oper == NODE_BUSH))
        {
            if (token->type == NODE_OPER && token->value.oper == NODE_EOF)
            {
                return Syntax_Error(tree, tokens);
            }

            node_t* next = Try_Get_Operation(tree, tokens); 

            if (node_3 == NULL)
            {
                node_3 = next;
            }
            else
            {
                node_t* seq = NULL;
                node_create_oper(tree, &seq, NODE_SEQ);
                seq->left = node_3;
                seq->right = next;
                node_3 = seq;
            }

            token = tokens->data[tokens->ptr];
        }

        node_destroy(tree, &tokens->data[tokens->ptr]);
        (tokens->ptr)++;

        SEMANTIC_LEAVE_SCOPE(&tree->scope_table);

        else_node->left = node_3;

        node_t* branches = NULL;
        node_create_oper(tree, &branches, NODE_SEQ);
        branches->left = node_2;
        branches->right = else_node;

        par_node->left = node_1;
        par_node->right = branches;
    }
    else
    {
        par_node->left = node_1;
        par_node->right = node_2;
    }

    return par_node;
}


// Assignment  ::=  Variable "купил пассивку" Sum_Sub_Expression
node_t* Try_Get_Assignment(tree_t* tree, tokens_t* tokens)
{
    if (tree == NULL || tokens == NULL || tokens->data == NULL) return NULL;

    node_t* node_1 = Try_Get_Variable(tree, tokens);
    if (node_1 == NULL) return NULL;

    node_t* token = tokens->data[tokens->ptr];
    if (token == NULL) return Syntax_Error(tree, tokens);

    if (!(token->type == NODE_OPER && token->value.oper == NODE_ASSIGN))
    {
        return Syntax_Error(tree, tokens);
    }

    node_t* par_node = token;
    tokens->data[tokens->ptr] = NULL;
    (tokens->ptr)++;

    node_t* node_2 = Try_Get_Sum_Sub_Expression(tree, tokens);
    if (node_2 == NULL) return NULL;

    SEMANTIC_PUT_VAR(&tree->scope_table, node_1->value.str);

    par_node->left = node_1;
    par_node->right = node_2;

    return par_node;
}

// Cycle ::= "Играть снова" "?" Sum_Sub_Expression "?" "зайти в катку" Operation* "ливнуть"
node_t* Try_Get_Cycle(tree_t* tree, tokens_t* tokens)
{
    node_t* par_node = tokens->data[tokens->ptr];  
    tokens->data[tokens->ptr] = NULL;
    (tokens->ptr)++;

    node_t* token = tokens->data[tokens->ptr];
    if (!(token->type == NODE_OPER && token->value.oper == NODE_QUEST))
    {
        return Syntax_Error(tree, tokens);
    }

    node_destroy(tree, &tokens->data[tokens->ptr]); 
    (tokens->ptr)++;

    node_t* node_1 = Try_Get_Comparison_Expression(tree, tokens); 

    token = tokens->data[tokens->ptr];
    if (!(token->type == NODE_OPER && token->value.oper == NODE_QUEST))
    {
        return Syntax_Error(tree, tokens);                  
    }

    node_destroy(tree, &tokens->data[tokens->ptr]);  
    (tokens->ptr)++;

    token = tokens->data[tokens->ptr];

    if (!(token->type == NODE_OPER && token->value.oper == NODE_START))
    {
        return Syntax_Error(tree, tokens);
    }

    node_destroy(tree, &tokens->data[tokens->ptr]);
    (tokens->ptr)++;

    SEMANTIC_ENTER_SCOPE(&tree->scope_table, SCOPE_CYCLE);

    node_t* node_2 = NULL;
    token = tokens->data[tokens->ptr];

    while (!(token->type == NODE_OPER && token->value.oper == NODE_LEAVE))
    {
        if (token->type == NODE_OPER && token->value.oper == NODE_EOF)
        {
            return Syntax_Error(tree, tokens);
        }

        node_t* next = Try_Get_Operation(tree, tokens);    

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

    node_destroy(tree, &tokens->data[tokens->ptr]);  
    (tokens->ptr)++;

    SEMANTIC_LEAVE_SCOPE(&tree->scope_table);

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
        return Syntax_Error(tree, tokens);
    }

    tokens->data[tokens->ptr] = NULL;
    (tokens->ptr)++;

    return node;
}

// Comparison_Expression   ::=  Sum_Sub_Expression {{""сильнее" | "слабее" | "почти сильнее" | "почти слабее" |
//  "такой же как" | "не такой же как""} Sum_Sub_Expression}*
node_t* Try_Get_Comparison_Expression(tree_t* tree, tokens_t* tokens)
{
    if (tree == NULL || tokens == NULL || tokens->data == NULL) return NULL;
    node_t* node_1 = Try_Get_Sum_Sub_Expression(tree, tokens);
    if (node_1 == NULL) return NULL;

    node_t* token = tokens->data[tokens->ptr];
    if (token == NULL)
    {
        return Syntax_Error(tree, tokens);
    }

    if (token->type != NODE_OPER)
    {
        return node_1;
    }

    switch (token->value.oper)
    {
        case NODE_ABOVE:
        case NODE_BELOW:
        case NODE_E_ABOVE:
        case NODE_E_BELOW:
        case NODE_EQUAL:
        case NODE_NOT_EQUAL:
            break;

        default:
            return node_1;
    }

    node_ops op = token->value.oper;
    if (node_destroy(tree, &tokens->data[tokens->ptr]) == TREE_ERROR) return NULL;
    (tokens->ptr)++;

    node_t* node_2 = Try_Get_Sum_Sub_Expression(tree, tokens);
    if (node_2 == NULL) return NULL;

    node_t* node = NULL;
    if (node_create_oper(tree, &node, op) == TREE_ERROR)
    {
        tree->error |= TREE_NODE_CREATE_FAIL;
        return NULL;
    }
    node->left = node_1;
    node->right = node_2;

    return node;
}


// Return ::= "Выйти в лобби" Sum_Sub_Expression
node_t* Try_Get_Return(tree_t* tree, tokens_t* tokens)
{
    if (tree == NULL || tokens == NULL || tokens->data == NULL) return NULL;

    node_t* par_node = tokens->data[tokens->ptr];
    if (par_node == NULL) return NULL;

    tokens->data[tokens->ptr] = NULL;
    (tokens->ptr)++;

    node_t* token = tokens->data[tokens->ptr];
    if (token == NULL)
    {
        return Syntax_Error(tree, tokens);
    }

    if (token->type == NODE_OPER && (token->value.oper == NODE_BUSH || token->value.oper == NODE_LEAVE ||
        token->value.oper == NODE_END || token->value.oper == NODE_EOF))
    {
        par_node->left = NULL;
    }
    else
    {
        par_node->left = Try_Get_Sum_Sub_Expression(tree, tokens);
        if (par_node->left == NULL) return NULL;
    }

    return par_node;
}

// Break ::= "Мама позвала"
node_t* Try_Get_Break(tree_t* tree, tokens_t* tokens)
{
    node_t* node = tokens->data[tokens->ptr];

    if (node == NULL || node->type != NODE_OPER || node->value.oper != NODE_BREAK)
    {
        return Syntax_Error(tree, tokens);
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
        return Syntax_Error(tree, tokens);
    }

    tokens->data[tokens->ptr] = NULL;
    (tokens->ptr)++;

    return node;
}

// Print_Func ::= "Задеанонить" "бойца" "(" Sum_Sub_Expression ")"
node_t* Try_Get_Print(tree_t* tree, tokens_t* tokens)
{
    node_t* par_node = tokens->data[tokens->ptr];  
    tokens->data[tokens->ptr] = NULL;
    (tokens->ptr)++;

    node_t* token = tokens->data[tokens->ptr];

    if (!(token->type == NODE_OPER && token->value.oper == NODE_BRAWLER))
    {
        return Syntax_Error(tree, tokens);              
    }
    node_destroy(tree, &tokens->data[tokens->ptr]);    
    (tokens->ptr)++;

    token = tokens->data[tokens->ptr];

    if (!(token->type == NODE_OPER && token->value.oper == NODE_LBR))
    {
        return Syntax_Error(tree, tokens);
    }
    node_destroy(tree, &tokens->data[tokens->ptr]);    
    (tokens->ptr)++;

    par_node->left = Try_Get_Sum_Sub_Expression(tree, tokens); 

    token = tokens->data[tokens->ptr];

    if (!(token->type == NODE_OPER && token->value.oper == NODE_RBR))
    {
        return Syntax_Error(tree, tokens);
    }
    node_destroy(tree, &tokens->data[tokens->ptr]);    
    (tokens->ptr)++;

    return par_node;
}

// Call_Function ::= Identifier ("бойцы" | "боец") "(" [Sum_Sub_Expression {"," Sum_Sub_Expression}*] ")"
node_t* Try_Get_Call_Function(tree_t* tree, tokens_t* tokens)
{
    node_t* par_node = Try_Get_Variable(tree, tokens);  
    node_t* token = tokens->data[tokens->ptr];

    if (!(token->type == NODE_OPER && token->value.oper == NODE_BRAWLER))
    {
        return Syntax_Error(tree, tokens);
    }
    node_destroy(tree, &tokens->data[tokens->ptr]);  
    (tokens->ptr)++;

    token = tokens->data[tokens->ptr];

    if (!(token->type == NODE_OPER && token->value.oper == NODE_LBR))
    {
        return Syntax_Error(tree, tokens);
    }
    node_destroy(tree, &tokens->data[tokens->ptr]);     
    (tokens->ptr)++;

    node_t* node_1 = NULL;
    token = tokens->data[tokens->ptr];

    if (!(token->type == NODE_OPER && token->value.oper == NODE_RBR))
    {
        node_1 = Try_Get_Sum_Sub_Expression(tree, tokens); 
        token = tokens->data[tokens->ptr];

        while (token->type == NODE_OPER && token->value.oper == NODE_COMMA)
        {
            node_destroy(tree, &tokens->data[tokens->ptr]); 
            (tokens->ptr)++;

            node_t* next = Try_Get_Sum_Sub_Expression(tree, tokens);  

            node_t* seq = NULL;
            node_create_oper(tree, &seq, NODE_SEQ);
            seq->left = node_1;
            seq->right = next;
            node_1 = seq;

            token = tokens->data[tokens->ptr];
        }
    }

    token = tokens->data[tokens->ptr];

    if (!(token->type == NODE_OPER && token->value.oper == NODE_RBR))
    {
        return Syntax_Error(tree, tokens);
    }
    node_destroy(tree, &tokens->data[tokens->ptr]);  
    (tokens->ptr)++;

    par_node->left = node_1;

    return par_node;
}

// Sum_Sub_Expression ::= Mul_Div_Expression { ("+" | "-") Mul_Div_Expression }
node_t* Try_Get_Sum_Sub_Expression(tree_t* tree, tokens_t* tokens)
{
    node_t* node_1 = Try_Get_Mul_Div_Expression(tree, tokens);          
    node_t* token = tokens->data[tokens->ptr];

    while (token->type == NODE_OPER && (token->value.oper == NODE_ADD || token->value.oper == NODE_SUB))
    {
        node_t* par_node = token;                                           
        tokens->data[tokens->ptr] = NULL;
        (tokens->ptr)++;

        node_t* node_2 = Try_Get_Mul_Div_Expression(tree, tokens);   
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
    node_t* node_1 = Try_Get_Degree_Expression(tree, tokens);      
    node_t* token = tokens->data[tokens->ptr];

    while (token->type == NODE_OPER && (token->value.oper == NODE_MUL || token->value.oper == NODE_DIV))
    {
        node_t* par_node = token;                                     
        tokens->data[tokens->ptr] = NULL;
        (tokens->ptr)++;

        node_t* node_2 = Try_Get_Degree_Expression(tree, tokens);    

        par_node->left = node_1;
        par_node->right = node_2;
        node_1 = par_node;

        token = tokens->data[tokens->ptr];
    }

    return node_1;
}

// Degree_Expression ::= Bracket_Expression {"^" Degree_Expression}
node_t* Try_Get_Degree_Expression(tree_t* tree, tokens_t* tokens)
{
    node_t* node_1 = Try_Get_Bracket_Expression(tree, tokens);     
    node_t* token = tokens->data[tokens->ptr];

    if (token->type == NODE_OPER && token->value.oper == NODE_DEG)
    {
        node_t* par_node = token;
        tokens->data[tokens->ptr] = NULL;
        (tokens->ptr)++;

        node_t* node_2 = Try_Get_Degree_Expression(tree, tokens); 

        par_node->left = node_1;
        par_node->right = node_2;

        return par_node;
    }

    return node_1;
}

// Bracket_Expression ::= "(" Sum_Sub_Expression ")" | Number | Variable | Math_Unary_Function | "-" Bracket_Expression
node_t* Try_Get_Bracket_Expression(tree_t* tree, tokens_t* tokens)
{
    node_t* token = tokens->data[tokens->ptr];

    if (token->type == NODE_OPER && token->value.oper == NODE_LBR)      
    {
        node_destroy(tree, &tokens->data[tokens->ptr]);        
        (tokens->ptr)++;

        node_t* node = Try_Get_Sum_Sub_Expression(tree, tokens);       

        token = tokens->data[tokens->ptr];

        if (!(token->type == NODE_OPER && token->value.oper == NODE_RBR))
        {
            return Syntax_Error(tree, tokens);
        }
        node_destroy(tree, &tokens->data[tokens->ptr]);        
        (tokens->ptr)++;

        return node;
    }

    else if (token->type == NODE_NUM)
    {
        return Try_Get_Number(tree, tokens);
    }

    else if (token->type == NODE_OPER && token->value.oper == NODE_SUB)
    {
        node_t* par_node = token;
        tokens->data[tokens->ptr] = NULL;
        (tokens->ptr)++;

        node_t* node_1 = NULL;
        node_create_num(tree, &node_1, 0);

        node_t* node_2 = Try_Get_Bracket_Expression(tree, tokens);

        par_node->left = node_1;
        par_node->right = node_2;

        return par_node;
    }

    else if (is_unary_oper(token))
    {
        return Try_Get_Math_Unary_Function(tree, tokens);
    }

    else if (token->type == NODE_VAR && tokens->data[tokens->ptr + 1]->type == NODE_OPER 
             && tokens->data[tokens->ptr + 1]->value.oper == NODE_BRAWLER)
    {
        return Try_Get_Call_Function(tree, tokens);
    }

    else
    {
        node_t* var_node = Try_Get_Variable(tree, tokens);
        if (var_node == NULL)
        {
            return NULL;
        }
        SEMANTIC_CHECK_VAR(&tree->scope_table, var_node->value.str);

        return var_node;
    }
}


// NOTE: Math_Unary_Function ::= ("ln" | "sin" | ...) "(" Sum_Sub_Expression ")"
node_t* Try_Get_Math_Unary_Function(tree_t* tree, tokens_t* tokens)
{
    node_t* node = tokens->data[tokens->ptr];
    tokens->data[tokens->ptr] = NULL;
    (tokens->ptr)++;

    node_t* token = tokens->data[tokens->ptr];
    if (!(token->type == NODE_OPER && token->value.oper == NODE_LBR))
    {
        return Syntax_Error(tree, tokens);
    }
    node_destroy(tree, &tokens->data[tokens->ptr]);       
    (tokens->ptr)++;

    node->left = Try_Get_Sum_Sub_Expression(tree, tokens); 

    token = tokens->data[tokens->ptr];
    if (!(token->type == NODE_OPER && token->value.oper == NODE_RBR))
    {
        return Syntax_Error(tree, tokens);
    }
    node_destroy(tree, &tokens->data[tokens->ptr]);
    (tokens->ptr)++;

    return node;
}

node_t* Syntax_Error(tree_t* tree, tokens_t* tokens)
{
    if (tree != NULL)
    {
        tree->error |= FILE_TREE_SYNTAX_ERROR;
    }
    printf("Syntax error! Last token number: [%zu]\n", tokens->ptr);
    print_node_value_dot(stdout, tokens->data[tokens->ptr]);
    printf("\n");

    return NULL;
}

