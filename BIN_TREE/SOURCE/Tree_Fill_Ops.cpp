#include "../HEADERS/Tree_Fill_Ops.h"
#include "../HEADERS/Tree_Print_Ops.h"

tree_error_t create_node_from_string(tree_t* tree, node_t** node, const char* str)
{
    if (tree == NULL || node == NULL || str == NULL)
    {
        return TREE_ERROR;
    }

    char* end = NULL;
    double num = strtod(str, &end);

    if (end != str && *end == '\0')
    {
        return node_create_num(tree, node, num);
    }

    for (size_t i = 0; i < COUNT_DIF_COMANDS; i++)
    {
        if (strcmp(str, get_oper_string((node_ops) i)) == 0)
        {
            return node_create_oper(tree, node, (node_ops) i);
        }
    }

    return node_create_var(tree, node, str);
}


ssize_t get_file_size(const char* NAME)
{
    struct stat file_info = {};

    if (stat(NAME, &file_info) != 0)
    {
        perror("File size unavailable\n");
        return UNVALIBLE_FILE_SIZE;
    }

    ssize_t size_of_file = file_info.st_size;

    if (size_of_file <= 0)
    {
        perror("File size unavailable\n");
        return UNVALIBLE_FILE_SIZE;
    }

    return size_of_file;
}


tree_error_t read_from_file(FILE* file, tree_t* tree, char** buffer, const char* file_name)
{
    if (tree == NULL) return TREE_ERROR;

    if (file == NULL || buffer == NULL || file_name == NULL)
    {
        #ifdef DEBUG
        tree->error |= TREE_FILE_NOT_OPEN;
        #endif

        return TREE_ERROR;
    }

    ssize_t file_size = get_file_size(file_name);

    if (file_size == UNVALIBLE_FILE_SIZE)
    {
        #ifdef DEBUG
        tree->error |= TREE_UNVALIBLE_FILE_SIZE;
        #endif

        return TREE_ERROR;
    }

    *buffer = (char*) calloc((size_t) file_size + 1, sizeof(char));

    if (*buffer == NULL)
    {
        #ifdef DEBUG
        tree->error |= TREE_NOT_MEMORY;
        #endif

        return TREE_ERROR;
    }

    size_t elem_reads = fread(*buffer, sizeof(char), (size_t) file_size, file);

    // if (elem_reads != (size_t) file_size)
    // {
    //     #ifdef DEBUG
    //     tree->error |= TREE_FILE_READ_FAILING;
    //     #endif

    //     free(*buffer);
    //     *buffer = NULL;

    //     return TREE_ERROR;
    // }

    return TREE_SUCCESS;
}


tree_error_t fill_tree(FILE* file, tree_t* tree, const char* file_name)
{
    if (tree == NULL) return TREE_ERROR;

    if (file == NULL)
    {
        #ifdef DEBUG
        tree->error |= TREE_FILE_NOT_OPEN;
        #endif

        return TREE_ERROR;
    }

    char* buffer = NULL;

    tree_error_t res_of_read = read_from_file(file, tree, &buffer, file_name);

    if (res_of_read == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    char* position = buffer;

    tree_error_t res_of_fill = pref_read_node(tree, &tree->root, &position);

    if (res_of_fill == TREE_SUCCESS)
    {
        skip_spaces(&position);

        if (*position != '\0')
        {
            #ifdef DEBUG
            tree->error |= FILE_TREE_SYNTAX_ERROR;
            #endif

            res_of_fill = TREE_ERROR;
        }
    }

    free(buffer);
    tree_set_parents(tree);

    if (res_of_fill == TREE_ERROR)
    {
        tree_destroy(tree);
        return TREE_ERROR;
    }

    return TREE_SUCCESS;
}

void skip_spaces(char** position)
{
    while (**position == ' ' || **position == '\n' || **position == '\t' || **position == '\r')
    {
        (*position)++;
    }
}

tree_error_t pref_expect_char(tree_t* tree, char** position, char expected)
{
    if (tree == NULL || position == NULL || *position == NULL)
    {
        return TREE_ERROR;
    }

    skip_spaces(position);

    if (**position != expected)
    {
        #ifdef DEBUG
        tree->error |= FILE_TREE_SYNTAX_ERROR;
        #endif

        return TREE_ERROR;
    }

    (*position)++;

    return TREE_SUCCESS;
}


tree_error_t read_string(tree_t* tree, char** position, char** read_str)
{
    if (tree == NULL || position == NULL || *position == NULL || read_str == NULL)
    {
        return TREE_ERROR;
    }

    if (pref_expect_char(tree, position, '"') == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    char* end = strchr(*position, '"');

    if (end == NULL || end == *position)
    {
        #ifdef DEBUG
        tree->error |= FILE_TREE_SYNTAX_ERROR;
        #endif

        return TREE_ERROR;
    }

    size_t len = (size_t) (end - *position);

    char* str = (char*) calloc(len + 1, sizeof(char));

    if (str == NULL)
    {
        #ifdef DEBUG
        tree->error |= TREE_NOT_MEMORY;
        #endif

        return TREE_ERROR;
    }

    memcpy(str, *position, len);

    *position = end + 1;
    *read_str = str;

    return TREE_SUCCESS;
}


tree_error_t pref_read_node(tree_t* tree, node_t** node, char** position)
{
    if (tree == NULL || node == NULL || position == NULL || *position == NULL)
    {
        return TREE_ERROR;
    }

    if (pref_expect_char(tree, position, '(') == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    char* str = NULL;

    if (read_string(tree, position, &str) == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    tree_error_t res_create_node = create_node_from_string(tree, node, str);

    free(str);

    if (res_create_node == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    skip_spaces(position);

    if (**position == ')')
    {
        (*position)++;
        return TREE_SUCCESS;
    }

    if (is_unary_oper(*node))
    {
        if (pref_read_node(tree, &(*node)->left, position) == TREE_ERROR)
        {
            return TREE_ERROR;
        }

        return pref_expect_char(tree, position, ')');
    }

    if( pref_read_node(tree, &(*node)->left, position) == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    if (pref_read_node(tree, &(*node)->right, position) == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    return pref_expect_char(tree, position, ')');
}

void set_parents(node_t* node, node_t* parent)
{
    if (node == NULL) return;
    node->parent = parent;

    set_parents(node->left, node);
    set_parents(node->right, node);
}

tree_error_t tree_set_parents(tree_t* tree)
{
    if (tree == NULL) return TREE_ERROR;

    set_parents(tree->root, NULL);

    return TREE_SUCCESS;
}