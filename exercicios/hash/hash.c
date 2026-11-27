#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

typedef uint32_t (*generateIndex)(char *, int);

typedef struct node
{
    char *val;
    struct node *prox;
} node;

typedef struct hash
{
    int tamMin;
    int tam;
    node **st;
    generateIndex func;
} hash;

uint32_t hash_horner(const char *s, int M)
{
    uint32_t h = 0;
    for (int i = 0; s[i] != '\0'; i++)
    {
        h = (251 * h + (uint8_t)s[i]) % M;
    }
    return h;
}

uint32_t hash_joaat(const char *s, int M)
{
    uint32_t h = 0;
    for (int i = 0; s[i] != '\0'; i++)
    {
        h += (uint8_t)s[i];
        h += (h << 10);
        h ^= (h >> 6);
    }
    h += (h << 3);
    h ^= (h >> 11);
    h += (h << 15);
    return h % M;
}

static bool is_prime(int N)
{
    if (N <= 1)
        return false;
    if (N <= 3)
        return true;
    if (N % 2 == 0 || N % 3 == 0)
        return false;
    for (int i = 5; i * i <= N; i += 6)
    {
        if (N % i == 0 || N % (i + 2) == 0)
            return false;
    }
    return true;
}
static int next_prime(int N)
{
    while (!is_prime(N))
        N++;
    return N;
}

void node_insert(node *n, char *string)
{
    node *novo = calloc(1, sizeof(node));

    novo->val = strdup(string);
    novo->prox = n;

    n = novo;
}

hash *HT_create(generateIndex gen)
{
    hash *ht = calloc(1, sizeof(hash));

    ht->func = gen;
    ht->tamMin = 21;
    ht->tam = ht->tamMin;

    ht->st = calloc(ht->tam, sizeof(node *));

    return ht;
}



void destroy_list(node *n)
{
    
    while (n != NULL)
    {
        node*prox=n->prox;
        free(n);
        n=prox;
    }
}

void HT_destroy(hash *ht)
{
    for (int i = 0; i < ht->tam - 1; i++)
    {
        destroy_list(ht->st[i]);
    }
    free(ht);
}

node *list_search(node *n, char *s)
{
    while (strcmp(n->val, s) != 0 && n != NULL)
    {
        n = n->prox;
    }
    if (n != NULL)
    {
        return n;
    }
    return NULL;
}

node *HT_search(hash *h, char *string)
{
    int index = h->func(string, h->tam);
    node *n = list_search(h->st[index], string);
    return n;
}

void HT_insert(hash *h, char *string)
{
    int index = h->func(string, h->tam);

    node_insert(h->st[index], string);
}