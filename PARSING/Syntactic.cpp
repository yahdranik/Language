#include "Syntactic.h"

// TODO: обяз сделать отдельный файл с грамматикой и добавить notes к каждой функции
//TODO: обработка ошибок 
// TODO: DSL

int main()
{
    setlocale(LC_ALL, "Russian");

    FILE* code = fopen(INPUT_FILE, "r");
    if (code == NULL)
    {
        perror("File INPUT don`t open\n");
        return -1;
    }
    
    char* buffer = {};
    tree_t tree = {};

    if (read_from_file(code, &tree, &buffer, INPUT_FILE) == TREE_ERROR)
    {
        fclose(code);
        printf("Reading from file to buffer failed\n");
        return -1;
    }
    fclose(code);                           

    char* cur = buffer;
    tree.root = General(&tree, &cur);

    if (tree.root == NULL)                  
    {
        free(buffer);
        return -1;
    }

    printf("root: %p   value: %d\n", (void*) tree.root, tree.root->value.oper);
    tree_set_parents(&tree);

    TREE_DUMP(&tree);
    tree_destroy(&tree);
    free(buffer);
}

node_t* General(tree_t* tree, char** pointer)
{
    node_t* node = NULL;

    while(strncmp(*pointer, "Выйти из игры", strlen("Выйти из игры")) != 0)
    {
        node = Try_Get_Operation(tree, pointer);
    }

    (*pointer)++;
    return node;
}

node_t* Try_Get_Operation(tree_t* tree, char** pointer)
{
    node_t* node = NULL;

    if (strncmp(*pointer, "Крысить", strlen("Крысить")) == 0)
    {
        (*pointer) += strlen("Крысить");
        node = Try_Get_Condition(tree, pointer);
    }

    else
    {
        node = Try_Get_Assignment(tree, pointer);
    }
    return node;
}

node_t* Try_Get_Condition(tree_t* tree, char** pointer)
{
    node_t* node_1 = NULL;

    if (**pointer != '?')
    {
        Syntax_Error(pointer);
        return node_1;
    }
    (*pointer)++;

    node_1 = Try_Get_Sum_Sub_Expression(tree, pointer);
    
    if (**pointer != '?')
    {
        Syntax_Error(pointer);
        return node_1;
    }
    (*pointer)++;

    if (strncmp(*pointer, "куст", strlen("куст")) == 0)
    {
        (*pointer) += strlen("куст");
        
        node_t* node_2 = Try_Get_Operation(tree, pointer);

        if (strncmp(*pointer, "куст", strlen("куст")) != 0)
        {
            Syntax_Error(pointer);
            return node_2;
        }

        (*pointer) += strlen("куст");
        
        node_t* par_node = NULL;
        node_create_oper(tree, &par_node, NODE_COND);
        par_node->left = node_1;
        par_node->right = node_2;

        return par_node;
    }

    else
    {
        Syntax_Error(pointer);
        return node_1;
    }

}

node_t* Try_Get_Assignment(tree_t* tree, char** pointer)
{
    node_t* node_1 = Try_Get_Variable(tree, pointer);

    if (strncmp(*pointer, "купил пассивку", strlen("купил пассивку")) != 0)
    {
        Syntax_Error(pointer);
        return node_1;
    }
    (*pointer) += strlen("купил пассивку");

    node_t* node_2 = Try_Get_Sum_Sub_Expression(tree, pointer);

    node_t* par_node = NULL;
    node_create_oper(tree, &par_node, NODE_ASSIGN);
    par_node->left =  node_1;
    par_node->right = node_2;

    return par_node;
}

node_t* Try_Get_Variable(tree_t* tree, char** pointer)
{
    char var[MAX_VAR_NAME_LEN] = {};
    node_t* node = NULL;
    size_t best_len = 0;

    for (size_t i = 0; i < COUNT_VARS; i++)
    {
        if (strncmp(*pointer, var_names[i], strlen(var_names[i])) == 0 && strlen(var_names[i]) > best_len)
        {
            best_len = strlen(var_names[i]);
            strncpy(var, *pointer, best_len);
            var[best_len] = '\0';
        }
    }
    if (var[0] == '\0') 
    {
        Syntax_Error(pointer);
        return node;
    }

    (*pointer) += best_len;

    while ((('0' <= **pointer && **pointer <= '9') || **pointer == '_') && strlen(var) + 1 < MAX_VAR_NAME_LEN)
    {
        strncat(var, *pointer, 1);
        (*pointer)++;
    }

    node_create_var(tree, &node, var);
    return node;
}

node_t* Try_Get_Number(tree_t* tree, char** pointer)
{
    int val = 0;
    char* tmp = *pointer; 
    while ('0' <= **pointer && **pointer <= '9')
    {
        val += val * 10 + **pointer - '0';
        (*pointer)++;
    }

    node_t* node = NULL;
    node_create_num(tree, &node, val);

    if (tmp == *pointer)
    {
        Syntax_Error(pointer);
    }

    return node;
}

node_t* Try_Get_Sum_Sub_Expression(tree_t* tree, char** pointer)
{
    node_t* node_1 = Try_Get_Mul_Div_Expression(tree, pointer);
    while (**pointer == '+' || **pointer == '-')
    {
        int op = **pointer;
        (*pointer)++;

        node_t* node_2 = Try_Get_Mul_Div_Expression(tree, pointer);

        node_t* par_node = NULL;
        if (op == '+')
        {
            node_create_oper(tree, &par_node, NODE_ADD);
        }

        else
        {
            node_create_oper(tree, &par_node, NODE_SUB);
        }

        par_node->left = node_1;
        par_node->right = node_2;
        node_1 = par_node;
    }

    return node_1;
}

node_t* Try_Get_Mul_Div_Expression(tree_t* tree, char** pointer)
{
    node_t* node_1 = Try_Get_Bracket_Expression(tree, pointer);
    while (**pointer == '*' || **pointer == '/')
    {
        char op = **pointer;
        (*pointer)++;

        node_t* node_2 = Try_Get_Bracket_Expression(tree, pointer);
        node_t* par_node = NULL;

        if (op == '*')
        {
            node_create_oper(tree, &par_node, NODE_MUL);
        }

        else
        {
            node_create_oper(tree, &par_node, NODE_DIV);
        }

        par_node->left = node_1;
        par_node->right = node_2;
        node_1 = par_node;
    }

    return node_1;
}

node_t* Try_Get_Bracket_Expression(tree_t* tree, char** pointer)
{
    if (**pointer == '(')
    {
        (*pointer)++;
        node_t* node = Try_Get_Sum_Sub_Expression(tree, pointer);

        if (**pointer != ')')
        {
            Syntax_Error(pointer);
        }

        (*pointer)++;
        return node;
    }

    else if (isdigit(**pointer))
    {
        return Try_Get_Number(tree, pointer);
    }

    for (size_t i = 0; i < COUNT_UNARY_FUNCS; i++)
    {
        if (strncmp(*pointer, func_names[i], strlen(func_names[i])) == 0)
        {
            return Try_Get_Function(tree, pointer);
        }
    }

    return Try_Get_Variable(tree, pointer);
}

node_t* Try_Get_Function(tree_t* tree, char** pointer)
{
    node_t* node = NULL;
    for (size_t i = 0; i < COUNT_UNARY_FUNCS; i++)
    {
        if (strncmp(*pointer, func_names[i], strlen(func_names[i])) == 0)
        {
            (*pointer) += strlen(func_names[i]);
            node_ops func =  (node_ops) (i + COUNT_BINARY_OPERS);
            node_create_oper(tree, &node, func);
            break;
        }
    }

    if (**pointer != '(')
    {
        Syntax_Error(pointer);
        return node;
    }

    node_t* node_2 = Try_Get_Sum_Sub_Expression(tree, pointer);
    node->left = node_2;

    if (**pointer != ')')
    {
        Syntax_Error(pointer);
    }

    return node;
}

void Syntax_Error(char** pointer)
{
    printf("Syntax error!\n");
    printf("NOT READEN STR: %s", *pointer);
}


bool is_correct_var_name(const char* variable)
{
    if (variable == NULL) return false;

    for (size_t i = 0; i < COUNT_VARS; i++)
    {
        size_t len = strlen(var_names[i]);

        if (strncmp(variable, var_names[i], len) == 0 && isdigit(variable[len]))
        {
            return true;
        }
    }

    return false;
}