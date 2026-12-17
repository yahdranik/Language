#ifndef PARSING_COMMON_H
#define PARSING_COMMON_H

#include <stdio.h>
#include "../../BIN_TREE/HEADERS/Tree_Common.h"
#define INPUT_FILE "TESTS/simple_correct_test.txt"

struct tokens_t
{
    node_t** data;
    size_t size;
    size_t capacity;
    size_t ptr;
};

const size_t MAX_VAR_NAME_LEN = 32;
const size_t COUNT_VARS = 81;               // кол-во персонажей 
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

#endif