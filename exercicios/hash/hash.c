#include "hash.h"

#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

struct node
{
    char *val;
    struct node *prox;
};

struct linkedList
{
    node *head;
};

struct hash
{
    int tamMin;
    int tam;
    int nInserts;
    linkedList *st;
    generateIndex func;
};

uint32_t hash_horner(const char *s, int M)
{
    uint32_t h = 0;
    for (int i = 0; s[i] != '\0'; i++)
    {
        h = (31 * h + (uint8_t)s[i]) % M;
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

static node *node_insert(node *n, const char *string)
{
    node *novo = calloc(1, sizeof(node));
    if (novo == NULL)
        return n;

    novo->val = strdup(string);
    if (novo->val == NULL)
    {
        free(novo);
        return n;
    }
    novo->prox = n;
    return novo;
}

hash *HT_create(generateIndex gen)
{
    hash *ht = calloc(1, sizeof(hash));
    if (ht == NULL)
        return NULL;

    ht->func = gen;
    ht->tamMin = 21;
    ht->tam = ht->tamMin;
    ht->nInserts=0;

    ht->st = calloc(ht->tam, sizeof *ht->st);
    if (ht->st == NULL)
    {
        free(ht);
        return NULL;
    }

    return ht;
}



static void destroy_list(node *n)
{

    while (n != NULL)
    {
        node*prox=n->prox;
        free(n->val);
        free(n);

        n=prox;
    }
}

void HT_destroy(hash *ht)
{
    for (int i = 0; i < ht->tam; i++)
    {
        destroy_list(ht->st[i].head);
    }
    free(ht->st);
    free(ht);
}

static node *list_search(node *n, char *s)
{
    while (n != NULL && strcmp(n->val, s) != 0)
    {
        n = n->prox;
    }
    return n;
}

node *HT_search(hash *h, char *string)
{
    int index = h->func(string, h->tam);
    node *n = list_search(h->st[index].head, string);
    return n;
}

void HT_insert(hash *h, char *string)
{
    int index = h->func(string, h->tam);

    h->st[index].head = node_insert(h->st[index].head, string);
    h->nInserts++;
    HT_resize(h);
}

void malware(hash *ht, int k)
{
    int size = 1;
    long long quantidade = 2;
    clock_t tempo_total = 0;

    while (quantidade < k)
    {
        size++;
        quantidade *= 2;
    }

    char string[2 * size + 1];
    string[2 * size] = '\0';
    for (int combinacao = 0; combinacao < k; combinacao++)
    {
        int n = combinacao;

        for (int i = 0; i < 2 * size; i += 2)
        {
            if (n % 2 == 0)
            {
                string[i] = 'B';
                string[i + 1] = 'B';
            }
            else
            {
                string[i] = 'A';
                string[i + 1] = 'a';
            }

            n /= 2;
        }

        clock_t inicio = clock();
        HT_insert(ht, string);
        tempo_total += clock() - inicio;
    }

    printf("Tempo total de inserção: %.6f s\n",
           (double)tempo_total / CLOCKS_PER_SEC);
}

void HT_print(const hash *ht)
{
    for (int i = 0; i < ht->tam; i++)
    {
        printf("%d:", i);
        for (const node *n = ht->st[i].head; n != NULL; n = n->prox)
        {
            printf(" -> %s", n->val);
        }
        putchar('\n');
    }
}

void HT_resize(hash *ht)
{

    if ((ht->tam>ht->tamMin&&ht->nInserts/ht->tam<=2)||ht->nInserts/ht->tam>=8)
    {
        printf("Tamanho da maior lista antes do resize: %d\n", greatestList(ht));
        int newSize = (ht->nInserts/ht->tam>=8)?next_prime(2*ht->tam):next_prime(ht->tam/2);
        if (newSize < ht->tamMin)
            {newSize = ht->tamMin;}
        linkedList *newSt = calloc(newSize,sizeof(*newSt));
        for (int i = 0; i < ht->tam; i++)
        {
            node *n = ht->st[i].head;
            while (n!=NULL)
            {
                node *prox=n->prox;
                int newIndex = ht->func(n->val,newSize);
                n->prox = newSt[newIndex].head;
                newSt[newIndex].head = n;
                n=prox;
            }
            
        }
        free(ht->st);
        ht->st=newSt;
        ht->tam=newSize;
        printf("Tamanho da maior lista depois do resize: %d\n", greatestList(ht));
    }
    
    
}

void HT_delete(hash *ht, char *s )
{
    int index = ht->func(s, ht->tam);
    node *n= ht->st[index].head;
    node *ant =NULL;

    while (n != NULL && strcmp(n->val, s) != 0)
    {   
        ant=n;
        n = n->prox;
    }
    if (n!=NULL)
    {
        if (ant==NULL)
        {
            ht->st[index].head=n->prox;
            free(n->val);
            free(n);
        }
        else
        {
            ant->prox=n->prox;
            free(n->val);
            free(n);
        }
        ht->nInserts--;
    }
    HT_resize(ht);
}

int listSz(linkedList l)
{
    node *n = l.head;
    int sz=0;
    while (n!=NULL)
    {
        sz++;
        n=n->prox;
    }
    return sz;
}

int greatestList(hash *ht)
{
    int greatest=0;
    for (int i = 0; i < ht->tam; i++)
    {
        int tam = listSz(ht->st[i]);
        if (tam>greatest)
        {
            greatest=tam;
        }
        
    }
    return greatest; 
    
}