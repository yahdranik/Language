#include "../HEADERS/Lexical.h"

// ? нужен ли сюда дсл если не используются вложенные формулы

tree_error_t tokens_init(tree_t* tree, tokens_t* tokens)
{
    if (tree == NULL || tokens == NULL)
    {
        return TREE_ERROR;
    }

    tokens->data = (node_t**) calloc(INIT_TOKENS_SIZE, sizeof(node_t*));
    if (tokens->data == NULL) 
    {
        tree->error |= TREE_NOT_MEMORY;
        return TREE_ERROR;
    }

    tokens->size = 0;
    tokens->capacity = INIT_TOKENS_SIZE;
    tokens->ptr = 0;

    return TREE_SUCCESS;
}

tree_error_t tokens_push(tree_t* tree, tokens_t* tokens, node_t* node)
{
    if (tree == NULL || tokens == NULL || node == NULL)
    {
        return TREE_ERROR;
    }

    if (tokens->size == tokens->capacity)
    {
        size_t new_capacity = tokens->capacity * 2;
        node_t** new_data = (node_t**) realloc(tokens->data, sizeof(node_t*) * new_capacity);

        if (new_data == NULL)
        {
            tree->error |= TREE_NOT_MEMORY;
            return TREE_ERROR;
        }

        tokens->data = new_data;
        tokens->capacity = new_capacity;
    }

    tokens->data[tokens->size] = node;
    tokens->size++;

    return TREE_SUCCESS;
}

void destroy_tokens(tree_t* tree, tokens_t* tokens)
{
    if (tree == NULL || tokens == NULL)
    {
        return;
    }

    for (size_t i = 0; i < tokens->size; i++)
    {
        if (tokens->data[i] != NULL)
        {
            node_destroy(tree, &tokens->data[i]);
        }
    }

    free(tokens->data);
    tokens->data = NULL;
    tokens->size = 0;
    tokens->capacity = 0;
    tokens->ptr = 0;
}

tree_error_t skip_spaces_and_comments(tree_t* tree, char** pointer)
{
    skip_spaces(pointer);

    while (strncmp(*pointer, "/анон/", strlen("/анон/")) == 0)
    {
        (*pointer) += strlen("/анон/");
        while (**pointer != '\0' && **pointer != '\n' && strncmp(*pointer, "/анон/", strlen("/анон/")) != 0)
        {
            (*pointer)++;
        }

        if (**pointer == '\0' || **pointer == '\n')
        {
            lexical_error(tree, *pointer);
            return TREE_ERROR;
        }

        (*pointer) += strlen("/анон/");
        skip_spaces(pointer);
    }

    return TREE_SUCCESS;
}


tree_error_t lex(tree_t* tree, tokens_t* tokens, char* buffer)
{
    if (tree == NULL || tokens == NULL || buffer == NULL)
    {
        return TREE_ERROR;
    }

    char* pointer = buffer;
    while (true)
    {
        if (skip_spaces_and_comments(tree, &pointer) == TREE_ERROR)
        {
            return TREE_ERROR;
        }
        if (*pointer == '\0')
        {
            break;
        }

        node_t* node = try_get_token(tree, &pointer);
        if (node == NULL)
        {
            lexical_error(tree, pointer);
            return TREE_ERROR;
        }

        if (tokens_push(tree, tokens, node) == TREE_ERROR)
        {
            node_destroy(tree, &node);
            return TREE_ERROR;
        }
    }

    node_t* node_EOF = NULL;
    if (node_create_oper(tree, &node_EOF, NODE_EOF) == TREE_ERROR)
    {
        tree->error |= TREE_NODE_CREATE_FAIL;
        return TREE_ERROR;
    }

    if (tokens_push(tree, tokens, node_EOF) == TREE_ERROR)
    {
        node_destroy(tree, &node_EOF);
        return TREE_ERROR;
    }

    return TREE_SUCCESS;
}

node_t* try_get_token(tree_t* tree, char** pointer)
{
    node_t* token = NULL;

    switch(**pointer)
    {
        case '?': 
            node_create_oper(tree, &token, NODE_QUEST);
            (*pointer)++;
            break;
        case '+':
            node_create_oper(tree, &token, NODE_ADD);
            (*pointer)++;
            break;
        case '-':
            node_create_oper(tree, &token, NODE_SUB);
            (*pointer)++;
            break;
        case '/':
            node_create_oper(tree, &token, NODE_DIV);
            (*pointer)++;
            break;
        case '*':
            node_create_oper(tree, &token, NODE_MUL);
            (*pointer)++;
            break;
        case '(':
            node_create_oper(tree, &token, NODE_LBR);
            (*pointer)++;
            break;
        case ')':
            node_create_oper(tree, &token, NODE_RBR);
            (*pointer)++;
            break;
        case ',':
            node_create_oper(tree, &token, NODE_COMMA);
            (*pointer)++;
            break;
        case '^':
            node_create_oper(tree, &token, NODE_DEG);
            (*pointer)++;
            break;

        default:
            token = try_get_long_oper(tree, pointer);
            break;
    }

    return token;
}

node_t* try_get_long_oper(tree_t* tree, char** pointer)
{
    if (tree == NULL || pointer == NULL || *pointer == NULL)
    {
        return NULL;
    }

    node_t* token = NULL;
    node_t* (*get_long_oper_funcs[])(tree_t*, char**) = {get_oper_brawler, get_oper_keywords, get_oper_unary_funcs, get_vars, get_identifier, get_nums};

    for (size_t i = 0; i < COUNT_GET_LONG_OPER_FUNCS; i++)
    {
        token = get_long_oper_funcs[i](tree, pointer);

        if (tree->error & TREE_NODE_CREATE_FAIL)
        {
            return NULL;
        }

        if (token != NULL)
        {
            return token;
        }
    }

    return token;
}

void lexical_error(tree_t* tree, char* pointer)
{
    if (tree != NULL) 
    {
        tree->error |= TREE_LEXICAL_ERROR;
    }
    printf("Lexical ERROR! String was not read: %s\n", pointer);
}

void print_tokens(tokens_t* tokens)
{
    if (tokens == NULL || tokens->data == NULL)
    {
        return;
    }

    for (size_t i = 0; i < tokens->size; i++)
    {
        if (tokens->data[i] == NULL)
        {
            printf("NULL TOKEN: [%zu]", i);
            continue;
        }
        printf("[%zu]", i);
        print_node_value_dot(stdout, tokens->data[i]);
        printf("\n");
    }
}

node_t* get_oper_brawler(tree_t* tree, char** pointer)
{
    if (tree == NULL || pointer == NULL || *pointer == NULL)
    {
        return NULL;
    }

    node_t* node = NULL;
    const char* brawler_forms[] = {"бойца", "бойцы", "боец", "бойцов"};
    size_t count_forms = sizeof(brawler_forms) / sizeof(brawler_forms[0]);

    for (size_t i = 0; i < count_forms; i++)
    {
        if (strncmp(*pointer, brawler_forms[i], strlen(brawler_forms[i])) == 0)
        {
            if (node_create_oper(tree, &node, NODE_BRAWLER) == TREE_ERROR)
            {
                tree->error |= TREE_NODE_CREATE_FAIL;
                return NULL;
            }

            (*pointer) += strlen(brawler_forms[i]);
            return node;
        }
    }

    return node;
}

node_t* get_oper_keywords(tree_t* tree, char** pointer)
{
    if (tree == NULL || pointer == NULL || *pointer == NULL)
    {
        return NULL;
    }
    node_t* token =  NULL;
    
    for (size_t i = 0; i < COUNT_KEYWORD_TOKENS; i++)
    {
        const char* long_oper = get_oper_string(keyword_tokens[i]);

        if (strncmp(*pointer, long_oper, strlen(long_oper)) == 0)
        {
            if (node_create_oper(tree, &token, keyword_tokens[i]) == TREE_ERROR)
            {
                tree->error |= TREE_NODE_CREATE_FAIL;
                return NULL;
            }

            (*pointer) += strlen(long_oper);
            return token;
        }
    }
    return token;
}

node_t* get_oper_unary_funcs(tree_t* tree, char** pointer)
{
    if (tree == NULL || pointer == NULL || *pointer == NULL)
    {
        return NULL;
    }
    node_t* token = NULL;

    for (size_t i = 0; i < COUNT_UNARY_FUNCS; i++)
    {
        if (strncmp(*pointer, func_names[i], strlen(func_names[i])) == 0)
        {
            if (node_create_oper(tree, &token, (node_ops) (i + COUNT_BINARY_OPERS)) == TREE_ERROR)
            {
                tree->error |= TREE_NODE_CREATE_FAIL;
                return NULL;
            }

            (*pointer) += strlen(func_names[i]);
            return token;
        }
    }
    return token;
}

bool is_identifier_char(char symbol)
{
    return (symbol >= 'a' && symbol <= 'z') || (symbol >= 'A' && symbol <= 'Z') ||
           (symbol >= '0' && symbol <= '9') || symbol == '_' || (unsigned char) symbol >= 128;
}

node_t* get_identifier(tree_t* tree, char** pointer)
{
    if (tree == NULL || pointer == NULL || *pointer == NULL)
    {
        return NULL;
    }

    if (!is_identifier_char(**pointer) || ('0' <= **pointer && **pointer <= '9'))
    {
        return NULL;
    }

    size_t len = 0;
    while (is_identifier_char((*pointer)[len]))
    {
        len++;
    }

    if (len >= MAX_VAR_NAME_LEN)
    {
        return NULL;
    }

    char name[MAX_VAR_NAME_LEN] = {};

    strncpy(name, *pointer, len);
    (*pointer) += len;

    node_t* node = NULL;

    if (node_create_var(tree, &node, name) == TREE_ERROR)
    {
        tree->error |= TREE_NODE_CREATE_FAIL;
        return NULL;
    }

    return node;
}

node_t* get_vars(tree_t* tree, char** pointer)
{
    if (tree == NULL || pointer == NULL || *pointer == NULL)
    {
        return NULL;
    }

    node_t* token = NULL;

    size_t best_len = 0;
    for (size_t i = 0; i < COUNT_VARS; i++)
    {
        if (strncmp(*pointer, var_names[i], strlen(var_names[i])) == 0 && strlen(var_names[i]) > best_len)
        {
            best_len = strlen(var_names[i]);
        }
    }

    if (best_len > 0)
    {
        char next_s = (*pointer)[best_len];

        if (((next_s >= 'a' && next_s <= 'z') || (next_s >= 'A' && next_s <= 'Z') ||
            (unsigned char) next_s >= 128 || next_s == '_'))
        {
            return NULL;
        }

        char var[MAX_VAR_NAME_LEN] = {};
        strncpy(var, *pointer, best_len);
        (*pointer) += best_len;

        while ('0' <= **pointer && **pointer <= '9')
        {
            if (strlen(var) + 1 >= MAX_VAR_NAME_LEN) return NULL;
            strncat(var, *pointer, 1);
            (*pointer)++;
        }

        if (node_create_var(tree, &token, var) == TREE_ERROR)
        {
            tree->error |= TREE_NODE_CREATE_FAIL;
            return NULL;
        }

        return token;
    }
    return token;
}

node_t* get_nums(tree_t* tree, char** pointer)
{
    if (tree == NULL || pointer == NULL || *pointer == NULL)
    {
        return NULL;
    }
    node_t* token = NULL;

    if ('0' <= **pointer && **pointer <= '9') 
    {
        double val = 0;
        while ('0' <= **pointer && **pointer <= '9')
        {
            val = val * 10 + (**pointer - '0');
            (*pointer)++;
        }

        node_create_num(tree, &token, val);
        return token;
    }
    return token;
}