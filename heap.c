#include "heap.h"

void swap_down(Heap heap, int index_value)
{
    int left = 2 * index_value + 1;
    int right = 2 * index_value + 2;

    while ((left < heap.size && heap.heap[left] < heap.heap[index_value]) ||
           (right < heap.size && heap.heap[right] < heap.heap[index_value]))
    {
        int smaller;

        if (right >= heap.size || heap.heap[left] < heap.heap[right])
            smaller = left;
        else
            smaller = right;

        int temp = heap.heap[index_value];
        heap.heap[index_value] = heap.heap[smaller];
        heap.heap[smaller] = temp;

        index_value = smaller;
        left = 2 * index_value + 1;
        right = 2 * index_value + 2;
    }
}

Heap heapify(int *array, int size)
{
    Heap heap;
    heap.heap = array;
    heap.size = size;
    for (int i = (size / 2) - 1; i >= 0; i--)
    {
        swap_down(heap, i);
    }
    return heap;
}

int extract_min(Heap *heap)
{
    if (heap->size == 0)
    {
        return -1;
    }
    int minval = heap->heap[0];
    heap->heap[0] = heap->heap[heap->size - 1];
    heap->size--;
    swap_down(*heap, 0);
    return minval;
}

void heap_sort(int *array, int size)
{
    Heap heap = heapify(array, size);
    for (int i = size - 1; i >= 0; i--)
    {
        int minval = extract_min(&heap);
        array[i] = minval; // coloca o menor no final
    }
}