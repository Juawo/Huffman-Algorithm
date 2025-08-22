#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffmanAlg.h"

int main()
{
    char texto[1024];
    printf("Digite o texto de entrada: ");
    if (fgets(texto, sizeof(texto), stdin) == NULL)
    {
        fprintf(stderr, "Erro ao ler entrada.\n");
        return 1;
    }

    size_t len = strlen(texto);
    if (len > 0 && texto[len - 1] == '\n')
        texto[len - 1] = '\0';


    int freq[256] = {0};
    for (int i = 0; texto[i] != '\0'; i++)
    {
        unsigned char c = texto[i];
        freq[c]++;
    }


    int unique = 0;
    for (int i = 0; i < 256; i++)
    {
        if (freq[i] > 0)
            unique++;
    }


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