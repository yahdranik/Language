#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>

#include "../BIN_TREE/HEADERS/Tree_Common.h"
#include "../BIN_TREE/HEADERS/Tree_Init_Ops.h"
#include "../BIN_TREE/HEADERS/Tree_Fill_Ops.h"
#include "../BIN_TREE/HEADERS/Tree_Print_Ops.h"

#define INPUT_FILE "TESTS/correct_tests.txt"

const size_t MAX_VAR_NAME_LEN = 32;
const size_t COUNT_VARS = 81; // кол-во персонажей в грамматичке
const size_t COUNT_UNARY_FUNCS = 13;
const char* const var_names[COUNT_VARS] = {"8-Бит", "Эмбер", "Анджело", "Эш", "Барли", "Беа", "Белль", "Берри", "Биби",
                                           "Бо", "Бонни", "Брок", "Булл", "Бастер", "Базз", "Байрон", "Карл", "Чарли", 
                                           "Честер", "Чак", "Клэнси", "Колетт", "Кольт", "Корделиус", "Ворон", "Дэррил", 
                                           "Даг", "Драко", "Динамайк", "Эдгар", "Эль Примо", "Эмз", "Фэнг", "Фрэнк", "Гейл", 
                                           "Джин", "Грей", "Грифф", "Гром", "Гас", "Хэнк", "Джеки", "Джанет", 
                                           "Джесси", "Кит", "Леон", "Лили", "Лола", "Лу", "Мэнди", "Макс", "Мэг", "Мелоди", 
                                           "Мико", "Мортис", "Мистер Пи", "Нани", "Нита", "Нори", "Олли", "Отис", "Пэм", 
                                           "Перл", "Пенни", "Пирс", "Пайпер", "Поко", "Р-Т", "Рико", "Роза", "Раффс", "Сэм", 
                                           "Сэнди", "Шелли", "Спайк", "Спраут", "Сквик", "Тара", "Тик", "Венди", "Виллоу"};

const char* const func_names[COUNT_UNARY_FUNCS] = {"ln", "sin", "cos", "tg", "ctg", "arcsin", "arccos", "arctg", "arcctg", "exp", "sh", "ch", "th"};

node_t* General(tree_t* tree, char** pointer);
node_t* Try_Get_Number(tree_t* tree, char** pointer);
node_t* Try_Get_Sum_Sub_Expression(tree_t* tree, char** pointer);
node_t* Try_Get_Mul_Div_Expression(tree_t* tree, char** pointer);
node_t* Try_Get_Bracket_Expression(tree_t* tree, char** pointer);
node_t* Try_Get_Operation(tree_t* tree, char** pointer);
node_t* Try_Get_Condition(tree_t* tree, char** pointer);
node_t* Try_Get_Assignment(tree_t* tree, char** pointer);
node_t* Try_Get_Variable(tree_t* tree, char** pointer);
node_t* Try_Get_Function(tree_t* tree, char** pointer);

bool is_correct_var_name(const char* variable);

void Syntax_Error(char** pointer);
