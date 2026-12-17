#ifndef TREE_COMMON
#define TREE_COMMON

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "../../PARSING/HEADERS/Semantic.h"
#define DEBUG

const size_t MAX_FILE_SIZE = 1024;
const size_t COUNT_OPS = 43;
const size_t COUNT_BINARY_OPERS = 6;

typedef uint32_t error_flags_t;
typedef void* elem_t;

enum node_type
{
    NODE_VAR            = 1,
    NODE_NUM            = 2,
    NODE_OPER           = 3,
    NODE_SYNTAX_ERROR   = 4,
    NODE_COMPILE_ERROR  = 5
};

enum node_ops
{
    NODE_ADD    = 0,
    NODE_SUB    = 1,
    NODE_DIV    = 2,
    NODE_MUL    = 3,
    NODE_DEG    = 4,
    NODE_LOG    = 5,

// Унарные типочки
    NODE_LN     = 6,
    NODE_SIN    = 7,
    NODE_COS    = 8,
    NODE_TG     = 9,
    NODE_CTG    = 10,
    NODE_ARCSIN = 11,
    NODE_ARCCOS = 12,
    NODE_ARCTG  = 13,
    NODE_ARCCTG = 14,
    NODE_EXP    = 15,
    NODE_SH     = 16,
    NODE_CH     = 17,
    NODE_TH     = 18,

// Операторы по ключевым словам 
    NODE_COND      = 19,
    NODE_ELSE      = 20,
    NODE_ASSIGN    = 21,
    NODE_SEQ       = 22,
    NODE_QUEST     = 23,
    NODE_BUSH      = 24,
    NODE_LBR       = 25,
    NODE_RBR       = 26,
    NODE_END       = 27,
    NODE_WHILE     = 28,
    NODE_START     = 29,
    NODE_LEAVE     = 30,
    NODE_BREAK     = 31,
    NODE_DEF_FUNC  = 32,
    NODE_COMMA     = 33,
    NODE_BRAWLER   = 34,
    NODE_RET       = 35,
    NODE_PRINT     = 36,
    NODE_ABOVE     = 37,
    NODE_BELOW     = 38,
    NODE_E_ABOVE   = 39,
    NODE_E_BELOW   = 40,
    NODE_EQUAL     = 41,
    NODE_NOT_EQUAL = 42,
    NODE_EOF       = 43
};

struct node_t
{
    node_type type;
    
    union
    {
        double num;
        char* str;
        enum node_ops oper;
    } value;

    node_t* parent;
    node_t* left;
    node_t* right;
};

struct tree_t
{
    node_t* root;
    scope_table_t scope_table;
    error_flags_t error;
};

enum tree_error_t
{
    TREE_SUCCESS = 0,
    TREE_ERROR   = 1
};

enum runtime_tree_error_codes
{
    TREE_OK                  = 0,
    TREE_NOT_MEMORY          = 1<<1,
    TREE_NODE_NULL_ADRESS    = 1<<2,
    TREE_INCORRECT_DEEP      = 1<<3,
    TREE_NULL_FUNC_DEST      = 1<<4,
    NULL_READ_FILE           = 1<<5,
    TREE_NULL_VALUE_ADRESS   = 1<<6,
    TREE_FILE_NOT_OPEN       = 1<<7,
    TREE_UNVALIBLE_FILE_SIZE = 1<<8,
    TREE_FILE_READ_FAILING   = 1<<9,
    TREE_NODE_CREATE_FAIL    = 1<<10,
    TREE_PRINT_LATEX_FAIL    = 1<<11,
    TREE_COMPILE_LATEX_FAIL  = 1<<16,
    TREE_NODE_NOT_CREATE     = 1<<18,
    TREE_SIMPLIFY_FAIL       = 1<<19
};

enum syntax_tree_error_codes
{
    TREE_INCORRECT_NODE_TYPE = 1<<12,
    TREE_INCORRECT_NODE      = 1<<13,
    FILE_TREE_SYNTAX_ERROR   = 1<<14,
    TREE_INCORRECT_OPER      = 1<<15,
    TREE_LEXICAL_ERROR       = 1<<17
};

static const char* const names_opers[] = {"+", "-", "/", "*", "^", "log", "ln", "sin", "cos", "tg",
                                          "ctg", "arcsin", "arccos", "arctg", "arcctg", "exp", "sh", "ch", "th", "Крысить", "Тимимся", "купил пассивку", ";",
                                          "?", "куст", "(", ")", "Выйти из бравла", "Играть снова", "зайти в катку", "ливнуть", "Мама позвала", "создать режим", ",", 
                                          "боец", "Выйти в лобби вместе с","Задеанонить", "сильнее","слабее","почти сильнее", "почти слабее","такой же как", "не такой же как", 
                                          "EOF"};

#endif