#ifndef HUFFMANALG_H
#define HUFFMANALG_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "heap.h"
#include "dfs.h"
#include <sys/types.h>

typedef unsigned int uint;

typedef struct Node
{
    char character;
    int frequency;
    struct Node *lef_child;
    struct Node *right_child;
} Node;

typedef struct DecodeMap
{
    char character;
    uint code; // Binary code
} Map;

typedef struct FrequencyMap
{
    char character;
    int frequency;
} FrequencyMap;

// From text this function made a tree
Node build_tree(char *text);
Map *build_map(Node *tree);
char *encode(char *text);
char *decode(char *code);

#endif