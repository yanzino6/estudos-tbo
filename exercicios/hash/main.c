#include "hash.h"

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    const int total = 20000;
    hash *tabela = HT_create(hash_horner);
    if (tabela == NULL)
        return EXIT_FAILURE;

    char chave[16];
    for (int i = 0; i < total; i++)
    {
        snprintf(chave, sizeof chave, "chave-%d", i);
        HT_insert(tabela, chave);
    }

    for (int i = 0; i < total; i++)
    {
        snprintf(chave, sizeof chave, "chave-%d", i);
        HT_delete(tabela, chave);
    }

    malware(tabela, total);
    HT_destroy(tabela);
    return EXIT_SUCCESS;
}
