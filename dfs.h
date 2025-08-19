#ifndef DFS_H
#define DFS_H

#include <stdio.h>
#include <stdlib.h>

typedef struct Edge {
    struct Vertex *to;      // vértice de destino
    struct Edge *next;      // próxima aresta
} Edge;

typedef struct Vertex {
    struct Vertex *parent;  // vértice pai na DFS
    Edge *edges;            // lista de arestas de saída
    Edge *current;          // próxima aresta a explorar
    int id;                 // identificador do vértice (opcional, para imprimir)
} Vertex;

typedef struct Graph {
    Vertex *vertices;       // lista de vértices
    int numVertices;        // quantidade de vértices
} Graph;

#endif