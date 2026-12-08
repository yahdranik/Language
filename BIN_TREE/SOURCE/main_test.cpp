#include "../HEADERS/Tree_Init_Ops.h"
#include "../HEADERS/Tree_Fill_Ops.h"
#include "../HEADERS/Tree_Print_Ops.h"

int main()
{
    FILE* file_tree = fopen(INPUT_TEST_FILE, "r");
    if (file_tree == NULL) return -1;

    FILE* out_file_tree = fopen(OUTPUT_TEST_FILE, "w");
    tree_t tree = {};
    
    if (tree_init(&tree) == TREE_ERROR)
    {
        printf("Init failed\n");
        return -1;
    }    
    if (fill_tree(file_tree, &tree, INPUT_TEST_FILE) == TREE_ERROR)
    {
        printf("Filling failed\n");
        return -1;
    }
    if (print_tree(out_file_tree, &tree) == TREE_ERROR)
    {
        printf("Print failed\n");
        return -1;
    }

    FILE* html = fopen(HTML_FILE, "w");
    TREE_DUMP(html, &tree);
    fclose(html);

    tree_destroy(&tree);
    
    fclose(file_tree);
    fclose(out_file_tree);
}