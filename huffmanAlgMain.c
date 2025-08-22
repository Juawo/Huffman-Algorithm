#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_HT 100

// Estrutura do nó da árvore de Huffman
struct MinHeapNode
{
    char data;                        
    unsigned freq;                    
    struct MinHeapNode *left, *right; 
};

// Estrutura para a min-heap
struct MinHeap
{
    unsigned size;              
    unsigned capacity;          
    struct MinHeapNode **array; 
};

// Cria novo nó
struct MinHeapNode *newNode(char data, unsigned freq)
{
    struct MinHeapNode *temp = (struct MinHeapNode *)malloc(sizeof(struct MinHeapNode));
    temp->left = temp->right = NULL;
    temp->data = data;
    temp->freq = freq;
    return temp;
}

// Cria min-heap
struct MinHeap *createMinHeap(unsigned capacity)
{
    struct MinHeap *minHeap = (struct MinHeap *)malloc(sizeof(struct MinHeap));
    minHeap->size = 0;
    minHeap->capacity = capacity;
    minHeap->array = (struct MinHeapNode **)malloc(minHeap->capacity * sizeof(struct MinHeapNode *));
    return minHeap;
}

// Troca de nós
void swapMinHeapNode(struct MinHeapNode **a, struct MinHeapNode **b)
{
    struct MinHeapNode *t = *a;
    *a = *b;
    *b = t;
}

// Função heapify
void minHeapify(struct MinHeap *minHeap, int idx)
{
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < (int)minHeap->size && minHeap->array[left]->freq < minHeap->array[smallest]->freq)
        smallest = left;

    if (right < (int)minHeap->size && minHeap->array[right]->freq < minHeap->array[smallest]->freq)
        smallest = right;

    if (smallest != idx)
    {
        swapMinHeapNode(&minHeap->array[smallest], &minHeap->array[idx]);
        minHeapify(minHeap, smallest);
    }
}

// Extrai menor nó da heap
struct MinHeapNode *extractMin(struct MinHeap *minHeap)
{
    // [2,4,3]
    struct MinHeapNode *temp = minHeap->array[0];
    minHeap->array[0] = minHeap->array[minHeap->size - 1];
    --minHeap->size;
    minHeapify(minHeap, 0);
    return temp;
}

// Insere na min-heap
void insertMinHeap(struct MinHeap *minHeap, struct MinHeapNode *minHeapNode)
{
    ++minHeap->size;
    int i = minHeap->size - 1;
    while (i && minHeapNode->freq < minHeap->array[(i - 1) / 2]->freq)
    {
        minHeap->array[i] = minHeap->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    minHeap->array[i] = minHeapNode;
}

// Constroi heap
void buildMinHeap(struct MinHeap *minHeap)
{
    int n = minHeap->size - 1;
    int i;
    for (i = (n - 1) / 2; i >= 0; --i)
        minHeapify(minHeap, i);
}

// Verifica folha
int isLeaf(struct MinHeapNode *root)
{
    return !(root->left) && !(root->right);
}

// Cria e inicializa min-heap
struct MinHeap *createAndBuildMinHeap(char data[], int freq[], int size)
{
    struct MinHeap *minHeap = createMinHeap(size);
    for (int i = 0; i < size; ++i)
        minHeap->array[i] = newNode(data[i], freq[i]);
    minHeap->size = size;
    buildMinHeap(minHeap);
    return minHeap;
}

// Constrói árvore de Huffman
struct MinHeapNode *buildHuffmanTree(char data[], int freq[], int size)
{
    struct MinHeapNode *left, *right, *top;
    struct MinHeap *minHeap = createAndBuildMinHeap(data, freq, size);

    while (minHeap->size != 1)
    {
        left = extractMin(minHeap);
        right = extractMin(minHeap);

        top = newNode('$', left->freq + right->freq); // '$' = nó interno
        top->left = left;
        top->right = right;

        insertMinHeap(minHeap, top);
    }
    return extractMin(minHeap);
}

// Armazena os códigos (recursivo)
void printCodes(struct MinHeapNode *root, int arr[], int top)
{
    if (root->left)
    {
        arr[top] = 0;
        printCodes(root->left, arr, top + 1);
    }
    if (root->right)
    {
        arr[top] = 1;
        printCodes(root->right, arr, top + 1);
    }
    if (isLeaf(root))
    {
        printf("%c: ", root->data);
        for (int i = 0; i < top; i++)
            printf("%d", arr[i]);
        printf("\n");
    }
}

// Função principal de Huffman
void HuffmanCodes(char data[], int freq[], int size)
{
    struct MinHeapNode *root = buildHuffmanTree(data, freq, size);
    int arr[MAX_TREE_HT], top = 0;
    printCodes(root, arr, top);
}

// Exemplo de uso

int main()
{
    char texto[1024];
    printf("Digite o texto de entrada: ");
    if (fgets(texto, sizeof(texto), stdin) == NULL)
    {
        fprintf(stderr, "Erro ao ler entrada.\n");
        return 1;
    }
    // Remove o '\n' se existir
    size_t len = strlen(texto);
    if (len > 0 && texto[len - 1] == '\n')
        texto[len - 1] = '\0';

    // Conta frequências
    int freq[256] = {0};
    for (int i = 0; texto[i] != '\0'; i++)
    {
        unsigned char c = texto[i];
        freq[c]++;
    }

    // Conta caracteres únicos
    int unique = 0;
    for (int i = 0; i < 256; i++)
    {
        if (freq[i] > 0)
            unique++;
    }

    // Monta arrays de caracteres e frequências
    char *arr = malloc(unique * sizeof(char));
    int *freqArr = malloc(unique * sizeof(int));
    int idx = 0;
    for (int i = 0; i < 256; i++)
    {
        if (freq[i] > 0)
        {
            arr[idx] = (char)i;
            freqArr[idx] = freq[i];
            idx++;
        }
    }

    printf("Codigos de Huffman:\n");
    HuffmanCodes(arr, freqArr, unique);

    free(arr);
    free(freqArr);
    return 0;
}