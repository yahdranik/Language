#include "PARSING/HEADERS/Parsing_Common.h"
#include "PARSING/HEADERS/Syntactic.h"
#include "PARSING/HEADERS/Lexical.h"
#include "BACKEND/Backend.h"

int main()
{
    setlocale(LC_ALL, "Russian");

    FILE* code = fopen(INPUT_FILE, "r");
    if (code == NULL)
    {
        perror("File INPUT don't open");
        return -1;
    }

    char* buffer = NULL;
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
    scope_table_init(&tree.scope_table);
    General(&tree, &tokens);
    destroy_tokens(&tree, &tokens);

    if (assembler_tree(&tree, "OUTPUT/quadratic.asm") == TREE_ERROR)
    {
        printf("Backend failed\n");

        tree_destroy(&tree);
        free(buffer);

        return -1;
    }
    scope_table_destroy(&tree.scope_table);
    tree_destroy(&tree);
    free(buffer);

    return 0;
}