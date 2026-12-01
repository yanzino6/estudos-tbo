#ifndef HASH_H
#define HASH_H

#include <stdint.h>

typedef struct hash hash;
typedef struct node node;
typedef struct linkedList linkedList;
typedef uint32_t (*generateIndex)(const char *, int);

uint32_t hash_horner(const char *s, int M);
uint32_t hash_joaat(const char *s, int M);

hash *HT_create(generateIndex gen);
void HT_destroy(hash *ht);
node *HT_search(hash *h, char *string);
void HT_insert(hash *h, char *string);
void HT_print(const hash *ht);
void malware(hash *ht, int k);
void HT_resize(hash *ht);
void HT_delete(hash *ht, char *s);
int listSz(linkedList l);
int greatestList(hash *ht);
#endif
