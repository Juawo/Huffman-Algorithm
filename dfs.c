#include <stdio.h>
#include <stdlib.h>
#include "dfs.h"

#define true 1
#define false 0

void depth_first_search(Graph *graph, Vertex *start) {
    Vertex *vertex, *next;
    Edge *edge;

    // Inicializa todos os vértices
    for (vertex = graph->vertices; vertex < graph->vertices + graph->numVertices; vertex++) {
        vertex->parent = NULL;
        vertex->current = vertex->edges;
    }

    // Define a raiz
    vertex = start;
    start->parent = start;

    while (1) {
        edge = vertex->current;

        if (edge != NULL) {           // Avança para o próximo vértice
            next = edge->to;
            vertex->current = edge->next;

            if (next->parent == NULL) {   // Se ainda não visitado
                next->parent = vertex;    // Marca o pai
                vertex = next;            // Move para o próximo
            }
        } else {                       // Volta para o pai
            if (vertex == start) break; // Se voltou à raiz, termina
            vertex = vertex->parent;    // Desempilha
        }
    }
}

