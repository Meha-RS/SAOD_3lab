#include "experiment.h"
#include "minheap.h"
#include "fibheap.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

double wtime() {
    struct timeval t;
    gettimeofday(&t, NULL);
    return (double)t.tv_sec + (double)t.tv_usec * 1E-6;
}

int getrand(int min, int max) {
    return (double)rand() / (RAND_MAX + 1.0) * (max - min) + min;
}

static minheap *fill_minheap(int n) {
    minheap *heap = minheap_create(n);
    for (int i = 0; i < n; ++i) {
        int key = getrand(10000, 200000);
        minheap_insert(heap, key, NULL);
    }
    return heap;
}

static fibheap *fill_fibheap(int n) {
    fibheap *heap = fibheap_create();
    for (int i = 0; i < n; ++i) {
        int key = getrand(10000, 200000);
        fibheap_insert(heap, key, NULL);
    }
    return heap;
}

void run_experiment_1() {
    int sizes[] = {50000, 100000, 150000, 200000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    int iterations = 20;

    printf("Таблица 1: Извлечение элемента с минимальным приоритетоми уменьшение приоритета ключа\n");
    printf("%-10s \t%-20s \t%-20s \t%-20s \t%-20s\n", 
           "N", "minheap_extractmin", "fibheap_extractmin", "minheap_decrease", "fibheap_decrease");
    for (int i = 0; i < num_sizes; ++i) {
        int n = sizes[i];
        srand(12345);

        double mh_ext_total = 0.0;
        double fh_ext_total = 0.0;
        double mh_dec_total = 0.0;
        double fh_dec_total = 0.0;

        for (int iter = 0; iter < iterations; ++iter) {
            // minheap extractmin
            minheap *mh_ext = fill_minheap(n);
            double t_start = wtime();
            minheap_extractmin(mh_ext);
            double t_end = wtime();
            mh_ext_total += (t_end - t_start);
            minheap_free(mh_ext);

            // fibheap extractmin
            fibheap *fh_ext = fill_fibheap(n);
            t_start = wtime();
            fibheap_extractmin(fh_ext);
            t_end = wtime();
            fh_ext_total += (t_end - t_start);
            fibheap_free(fh_ext);

            // minheap decrease_key
            minheap *mh_dec = fill_minheap(n);
            int root_key = mh_dec->data[0].key;
            t_start = wtime();
            minheap_decrease_key(mh_dec, root_key, root_key - 1);
            t_end = wtime();
            mh_dec_total += (t_end - t_start);
            minheap_free(mh_dec);

            // fibheap decrease_key
            fibheap *fh_dec = fill_fibheap(n);
            fibheap_node *root_node = fh_dec->min;
            t_start = wtime();
            fibheap_decrease_key(fh_dec, root_node, root_node->key - 1);
            t_end = wtime();
            fh_dec_total += (t_end - t_start);
            fibheap_free(fh_dec);
        }

        double mh_ext_avg = mh_ext_total / iterations;
        double fh_ext_avg = fh_ext_total / iterations;
        double mh_dec_avg = mh_dec_total / iterations;
        double fh_dec_avg = fh_dec_total / iterations;

        printf("%-10d \t%-20.9f \t%-20.9f \t%-20.9f \t%-20.9f\n", 
               n, mh_ext_avg, fh_ext_avg, mh_dec_avg, fh_dec_avg);
    }
    printf("\n");
}

void run_experiment_2() {
    int sizes[] = {50000, 100000, 150000, 200000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);

    printf("Таблица 2: Извлечение всех элементов и уменьшение приоритета всех ключей\n");
    printf("%-10s \t%-20s \t%-20s \t%-20s \t%-20s\n", 
           "N", "minheap_extractmin", "fibheap_extractmin", "minheap_decrease", "fibheap_decrease");

    for (int i = 0; i < num_sizes; ++i) {
        int n = sizes[i];
        srand(12345);

        // minheap: извлечение всех
        minheap *mh_ext = fill_minheap(n);
        double t_start = wtime();
        while (mh_ext->size > 0) {
            minheap_extractmin(mh_ext);
        }
        double t_end = wtime();
        double mh_ext_total = t_end - t_start;
        minheap_free(mh_ext);

        // fibheap: извлечение всех
        fibheap *fh_ext = fill_fibheap(n);
        t_start = wtime();
        while (fh_ext->min != NULL) {
            fibheap_extractmin(fh_ext);
        }
        t_end = wtime();
        double fh_ext_total = t_end - t_start;
        fibheap_free(fh_ext);

        //minheap: уменьшение ключа корня N раз
        minheap *mh_dec = fill_minheap(n);
        t_start = wtime();
        for (int k = 0; k < n; ++k) {
            int root_key = mh_dec->data[0].key;
            minheap_decrease_key(mh_dec, root_key, root_key - 1);
        }
        t_end = wtime();
        double mh_dec_total = t_end - t_start;
        minheap_free(mh_dec);

        //fibheap: уменьшение ключа корня N раз
        fibheap *fh_dec = fill_fibheap(n);
        t_start = wtime();
        for (int k = 0; k < n; ++k) {
            fibheap_node *root = fh_dec->min;
            fibheap_decrease_key(fh_dec, root, root->key - 1);
        }
        t_end = wtime();
        double fh_dec_total = t_end - t_start;
        fibheap_free(fh_dec);

        printf("%-10d \t%-20.9f \t%-20.9f \t%-20.9f \t%-20.9f\n", 
               n, mh_ext_total, fh_ext_total, mh_dec_total, fh_dec_total);
    }
    printf("\n");
}

/*
static void print_pretty(fibheap *heap) {
    if (!heap->min)
        return;
    fibheap_node *roots[100];
    int count = 0;
    fibheap_node *curr = heap->min;
    do {
        roots[count++] = curr;
        curr = curr->right;
    } while (curr != heap->min);

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (roots[j]->key > roots[j+1]->key) {
                fibheap_node *tmp = roots[j];
                roots[j] = roots[j+1];
                roots[j+1] = tmp;
            }
        }
    }

    for (int i = 0; i < count; i++) {
        printf("[%d] ", roots[i]->key);
        if (roots[i]->child) {
            fibheap_node *c = roots[i]->child;
            fibheap_node *s = c;
            printf("-> (");
            do {
                printf("%d ", c->key);
                c = c->right;
            } while (c != s);
            printf(")");
        }
        printf("\n");
    }
} */

void print_in_slide(){
    fibheap_node *n22 = create_node(22);
    fibheap_node *n8 = create_node(8);
    fibheap_node *n21 = create_node(21);
    fibheap_node *n4 = create_node(4);
    fibheap_node *n17 = create_node(17);
    fibheap_node *n31 = create_node(31);

    fibheap_node *n7 = create_node(7);
    fibheap_node *n11 = create_node(11);
    fibheap_node *n9 = create_node(9);
    fibheap_node *n42 = create_node(42);
    fibheap_node *n15 = create_node(15);
    fibheap_node *n29 = create_node(29);
    fibheap_node *n34 = create_node(34);
    fibheap_node *n46 = create_node(46);
    fibheap_node *n37 = create_node(37);

    add_to_ring(&n4->child, n7);
    add_to_ring(&n4->child, n11);
    add_to_ring(&n4->child, n9);
    n7->parent = n4; n4->degree++;
    n11->parent = n4; n4->degree++;
    n9->parent = n4; n4->degree++;

    add_to_ring(&n7->child, n42);
    n42->parent = n7; n7->degree++;

    add_to_ring(&n9->child, n15);
    n15->parent = n9; n9->degree++;

    add_to_ring(&n17->child, n29);
    n29->parent = n17; n17->degree++;

    add_to_ring(&n31->child, n34);
    add_to_ring(&n31->child, n46);
    n34->parent = n31; n31->degree++;
    n46->parent = n31; n31->degree++;

    add_to_ring(&n34->child, n37);
    n37->parent = n34; n34->degree++;

    fibheap *heap = fibheap_create();
    add_to_ring(&heap->min, n22);
    add_to_ring(&heap->min, n8);
    add_to_ring(&heap->min, n21);
    add_to_ring(&heap->min, n4);
    add_to_ring(&heap->min, n17);
    add_to_ring(&heap->min, n31);
    heap->min = n4;
    heap->size = 14;

    printf("До:\n");
    fibheap_print(heap);
    printf("\n\nПосле:\n");
    fibheap_node *z = heap->min;

    if (z->child != NULL) {
        fibheap_node *child = z->child;
        fibheap_node *start = child;
        do {
            fibheap_node *next = child->right;
            child->parent = NULL;
            child->right = heap->min;
            child->left = heap->min->left;
            heap->min->left->right = child;
            heap->min->left = child;
            child = next;
        } while (child != start);
    }

    z->left->right = z->right;
    z->right->left = z->left;

    if (z == z->right)
        heap->min = NULL;
    else
        heap->min = z->right;
    heap->size--;
    fibheap_print(heap);
}