#include "../HEADERS/Parsing_Common.h"
#include "../HEADERS/Syntactic.h"
#include "../HEADERS/Lexical.h"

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

    scope_table_init(&tree.scope_table);

    General(&tree, &tokens);
    destroy_tokens(&tree, &tokens);
    tree_destroy(&tree);
    free(buffer);
}