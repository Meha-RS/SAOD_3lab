#ifndef FIBHEAP_H
#define FIBHEAP_H

#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

typedef struct fibheap_node {
    int key;
    char *value;
    size_t degree;
    bool mark;
    
    struct fibheap_node *parent;
    struct fibheap_node *child;
    struct fibheap_node *left;
    struct fibheap_node *right;
} fibheap_node;

typedef struct fibheap {
    fibheap_node *min;
    size_t size;
} fibheap;


fibheap *fibheap_create(void);
void fibheap_free(fibheap *heap);
fibheap *fibheap_insert(fibheap *heap, int key, char *value);
fibheap *fibheap_min(fibheap *heap);
fibheap *fibheap_union(fibheap *heap1, fibheap *heap2);
fibheap *fibheap_extractmin(fibheap *heap);
fibheap *fibheap_decrease_key(fibheap *heap, fibheap_node *node, int newkey);
fibheap *fibheap_delete(fibheap *heap, int key);

void fibheap_print(const fibheap *heap);

fibheap_node* create_node(int key);
void add_to_ring(fibheap_node **head, fibheap_node *node);
void set_parent(fibheap_node *parent, fibheap_node *child);
void fibheap_add_to_root_list(fibheap *heap, fibheap_node *node);

#endif