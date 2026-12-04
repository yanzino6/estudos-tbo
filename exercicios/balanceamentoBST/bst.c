#include "bst.h"
#include <stdio.h>
#include <stdlib.h>

struct bst
{
    int key;
    bst *l;
    bst *r;
    int sz;

};

static int treeSize(bst *b)
{
    if (b==NULL)
    {
        return 0;
    }
    return b->sz;
}

bst *bstInit()
{
    bst *b = NULL;
    return b;
}

void bstDestroy(bst *b)
{
    if (b != NULL)
    {
        if (b->l != NULL)
        {
            bstDestroy(b->l);
        }
        if (b->r != NULL)
        {
            bstDestroy(b->r);
        }
        free(b);
    }
}

int bstHeight(bst *b)
{
    if (b == NULL)
    {
        return -1;
    }

    int hleft = bstHeight(b->l) + 1;
    int hright = bstHeight(b->r) + 1;

    if (hleft > hright)
    {
        return hleft;
    }
    else
    {
        return hright;
    }
}

bst *rotate_right(bst *n)
{
    bst *t = n->l;
    n->l = t->r;
    t->r = n;
    n->sz = treeSize(n->l) + treeSize(n->r) + 1;
    t->sz = treeSize(t->l) + treeSize(t->r) + 1;
    return t;
}

bst *rotate_left(bst *n)
{
    bst *t = n->r;
    n->r = t->l;
    t->l = n;
    n->sz = treeSize(n->l) + treeSize(n->r) + 1;
    t->sz = treeSize(t->l) + treeSize(t->r) + 1;
    return t;
}

int rank (bst *b, int key)
{
    if (b==NULL)
    {
        return;
    }
    else if (key>b->key)
    {
        return 1+treeSize(b->l)+rank(b->r,key);
    }
    else if (key<b->key)
    {
        return rank(b->l,key);
    }
    else
    {
        return treeSize(b->l);
    }
}

bst *partition(bst *b, int k)
{

    int t=treeSize(b->l);

    if (t>k)
    {
        b->l=partition(b->l,k);
        b=rotate_right(b);
    }
    else if (t<k)
    {
        b->r=partition(b->r,k-t-1);
        b=rotate_left(b);
    }
    return b;
}

bst *balance(bst*b)
{
    if (treeSize(b)<2)
    {
        return b;
    }
    b=partition(b,treeSize(b)/2);
    b->l=balance(b->l);
    b->r=balance(b->r);
    return b;
}

bst *bstInsertKey(bst *b, int key, int *inseriu)
{

    if (b == NULL)
    {
        b = malloc(sizeof(bst));
        b->l = NULL;
        b->r = NULL;
        b->key = key;
        b->sz=1;
        *inseriu=1;
    }

    else if (key < b->key)
    {
        b->l = bstInsertKey(b->l, key,inseriu);
        if (*inseriu) {b = rotate_right(b);}
    }
    else if (key > b->key)
    {
        b->r = bstInsertKey(b->r, key,inseriu);
        if (*inseriu) {b = rotate_left(b);}
    }

    return b;
}