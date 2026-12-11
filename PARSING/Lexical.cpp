#include "Lexical.h"

// ? нужен ли сюда дсл если не используются вложенные формулы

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

    tokens_t tokens = {};
    tokens_init(&tree, &tokens);
    lex(&tree, &tokens, buffer);

    print_tokens(&tokens);
    destroy_tokens(&tree, &tokens);
    free(buffer);
}

tree_error_t tokens_init(tree_t* tree, tokens_t* tokens)
{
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

void destroy_tokens(tree_t* tree, tokens_t *tokens)
{
    for (size_t i = 0; i < tokens->size; i++)
    {
        node_destroy(tree, &tokens->data[i]);
    }

    free(tokens->data);
    tokens->data = NULL;
    tokens->size = 0;
    tokens->capacity = 0;
    tokens->ptr = 0;
}

tree_error_t lex(tree_t* tree, tokens_t* tokens, char* buffer)
{
    if (tree == NULL || tokens == NULL || buffer == NULL)
    {
        return TREE_ERROR;
    }

    char* pointer = buffer;
    skip_spaces(&pointer);

    while(*pointer != '\0')
    {
        node_t* node = try_get_token(tree, &pointer);

        if (node == NULL)
        {
            lexical_error(pointer);
            return TREE_ERROR;
        }

        if (tokens_push(tree, tokens, node) == TREE_ERROR) return TREE_ERROR;
        skip_spaces(&pointer);
    }

    node_t* node_EOF = NULL;
    if (node_create_oper(tree, &node_EOF, NODE_EOF) == TREE_ERROR) return TREE_ERROR;
    if (tokens_push(tree, tokens, node_EOF) == TREE_ERROR) return TREE_ERROR;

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
            
        default:
            token = try_get_long_oper(tree, pointer);
            break;
    }

    return token;
}

node_t* try_get_long_oper(tree_t* tree, char** pointer)
{
    node_t* token = NULL;

    for (size_t i = 0; i < COUNT_KEYWORD_TOKENS; i++)
    {
        const char* long_oper = get_oper_string(keyword_tokens[i]);
        if (strncmp(*pointer, long_oper, strlen(long_oper)) == 0)
        {
            node_create_oper(tree, &token, keyword_tokens[i]);
            (*pointer) += strlen(long_oper);
            return token;
        }
    }

    for (size_t i = 0; i < COUNT_UNARY_FUNCS; i++)
    {
        if (strncmp(*pointer, func_names[i], strlen(func_names[i])) == 0)
        {
            node_create_oper(tree, &token, (node_ops) (i + COUNT_BINARY_OPERS));
            (*pointer) += strlen(func_names[i]);
            return token;
        }
    }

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
        char var[MAX_VAR_NAME_LEN] = {};
        strncpy(var, *pointer, best_len);
        (*pointer) += best_len;

        while ('0' <= **pointer && **pointer <= '9')
        {
            if (strlen(var) + 1 >= MAX_VAR_NAME_LEN) return NULL;

            strncat(var, *pointer, 1);
            (*pointer)++;
        }

        node_create_var(tree, &token, var);
        return token;
    }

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

    return NULL; 
}

void lexical_error(char* pointer)
{
    printf("Lexical ERROR! String was not readen: %s\n", pointer);
}

void print_tokens(tokens_t* tokens)
{
    for (size_t i = 0; i < tokens->size; i++)
    {
        printf("[%zu]", i);
        print_node_value_dot(stdout, tokens->data[i]);
        printf("\n");
    }
}