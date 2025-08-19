#ifndef HUFFMANALG_H
#define HUFFMANALG_H

#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    char character;
    int frequency;
    struct Node *lef_child;
    struct Node *rigth_child;
} Node;



#endif