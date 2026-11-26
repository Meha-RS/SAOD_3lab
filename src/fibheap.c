#include "fibheap.h"

// Безопасное выделение
static void *xmalloc(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL && size > 0) {
        fprintf(stderr, "Ошибка: не удалось выделить память (%zu байт)\n", size);
        exit(EXIT_FAILURE);
    }
    return ptr;
}


// Создание
fibheap *fibheap_create(void){
    fibheap *heap = (fibheap *)xmalloc(sizeof(fibheap));
    heap->min = NULL;
    heap->size = 0;
    return heap;
}

// Освобождение
static void fibheap_free_node(fibheap_node *node){
    if(node == NULL)
        return;

    if(node->child != NULL){
        fibheap_node *child = node->child;
        fibheap_node *start = child;
        do{
            fibheap_node *next = child->right;
            fibheap_free_node(child);
            child = next;
        } while(child != start);
    }

    free(node->value);
    free(node);
}

void fibheap_free(fibheap *heap){
    if(heap == NULL)
        return;

    if(heap->min != NULL){
        fibheap_node *root = heap->min;
        fibheap_node *start = root;
        do{
            fibheap_node *next = root->right;

            fibheap_free_node(root);
            root = next;
        } while(root != start);
    }

    free(heap);
}


// Вставка
void fibheap_add_to_root_list(fibheap *heap, fibheap_node *node){
    if(heap->min == NULL){
        node->left = node;
        node->right = node;
        heap->min = node;
    } else {
        node->right = heap->min;
        node->left = heap->min->left;
        heap->min->left->right = node;
        heap->min->left = node;
    }
}

fibheap *fibheap_insert(fibheap *heap, int key, char *value){
    if(heap == NULL)
        return NULL;

    fibheap_node *node = (fibheap_node *)xmalloc(sizeof(fibheap_node));
    node->key = key;

    node->value = NULL;
    if(value != NULL && strlen(value) > 0){
        size_t len = strlen(value) + 1;
        node->value = (char *)xmalloc(len);
        strcpy(node->value, value);
    }

    node->degree = 0;
    node->mark = false;
    node->parent = NULL;
    node->child = NULL;
    node->left = node;
    node->right = node;

    fibheap_add_to_root_list(heap, node);

    if(heap->min == NULL || key < heap->min->key)
        heap->min = node;

    heap->size++;
    return heap;
}


// Работа с минимумами
fibheap *fibheap_min(fibheap *heap){
    if(heap == NULL || heap->min == NULL)
        return NULL;
    return heap;
}

static void fibheap_link(fibheap_node *y, fibheap_node *x){
    y->left->right = y->right;
    y->right->left = y->left;

    y->parent = x;
    if(x->child == NULL){
        x->child =y;
        y->left = y;
        y->right = y;
    } else {
        y->right = x->child;
        y->left = x->child->left;
        x->child->left->right = y;
        x->child->left = y;
    }

    x->degree++;
    y->mark = false;
}

static size_t fibheap_max_degree(size_t n){
    if(n == 0)
        return 1;
    size_t deg = 1;
    size_t pow2 = 2;
    while(pow2 <= n){
        pow2 *= 2;
        deg++;
    }
    return deg + 1;
}

static void fibheap_consolidate(fibheap *heap){
    if(heap->min == NULL)
        return;

    // Вычисляем максимальную возможную степень и создаем массив-карту
    size_t max_deg= fibheap_max_degree(heap->size);
    fibheap_node **A = (fibheap_node **)xmalloc(sizeof(fibheap_node *) * max_deg);
    for(size_t i = 0; i < max_deg; ++i)
        A[i] = NULL;

    // Считаем количество корней в циклическом списке
    size_t num_roots = 0;
    fibheap_node *x = heap->min;
    if(x != NULL)
        do{
            num_roots++;
            x = x->right;
        } while(x != heap->min);

    // Сохраняем все корни в массив (чтобы не сломать список при слиянии)
    fibheap_node **roots = (fibheap_node **)xmalloc(sizeof(fibheap_node *) * num_roots);
    x = heap->min;
    for(size_t i = 0; i < num_roots; ++i){
        roots[i] = x;
        x = x->right;
    }

    // Раскладываем корни по массиву A по их степеням
    for(size_t i = 0; i < num_roots; ++i){
        fibheap_node *w = roots[i];
        size_t d = w->degree;

        // Если в ячейке уже есть дерево с такой же степенью — сливаем их
        while(A[d] != NULL){
            fibheap_node *y = A[d];
            if(w->key > y->key){ // Меньший ключ должен стать родителем
                fibheap_node *tmp = w;
                w = y;
                y = tmp;
            }

            fibheap_link(y, w); // Делаем y ребенком w

            A[d] = NULL; // Очищаем текущую ячейку
            d++;         // У нового дерева степень увеличилась
        }

        A[d] = w; // Кладем дерево в свободную ячейку
    }

    // Ищем новый минимум среди всех деревьев в массиве A
    heap->min = NULL;
    for(size_t i = 0; i < max_deg; ++i)
        if(A[i] != NULL)
            if(heap->min == NULL || A[i]->key < heap->min->key)
                heap->min = A[i];

    free(A);
    free(roots);
}

fibheap *fibheap_extractmin(fibheap *heap){
    if(heap == NULL || heap->min == NULL)
        return NULL;

    fibheap_node *z = heap->min; // узел, который мы удаляем

    // Переносим всех детей z в корневой список
    if(z->child != NULL){
        fibheap_node *child = z->child;
        fibheap_node *start = child;

        do{
            fibheap_node *next = child->right; // Запоминаем следующего
            child->parent = NULL;              // Теперь он корень
            fibheap_add_to_root_list(heap, child);
            child = next;
        } while(child != start);
    }

    // Удаляем z из корневого списка
    z->left->right = z->right;
    z->right->left = z->left;

    // Обновляем минимум
    if(z == z->right)
        heap->min = NULL; // Если z был единственным
    else{
        heap->min = z->right; // Временный минимум
        fibheap_consolidate(heap); // Уплотняем и находим настоящий минимум
    }

    // Освобождаем память удаленного узла
    free(z->value);
    free(z);
    heap->size--;
    return heap;
}


// Слияние
fibheap *fibheap_union(fibheap *heap1, fibheap *heap2){
    if(heap1 == NULL)
        return heap2;
    if(heap2 == NULL)
        return heap1;

    if(heap1->min == NULL){
        heap1->min = heap2->min;
        heap1->size += heap2->size;
        free(heap2);
        return heap1;
    }
    if(heap2->min == NULL){
        heap1->size += heap2->size;
        free(heap2);
        return heap1;
    }

    fibheap_node *min1 = heap1->min;
    fibheap_node *min2 = heap2->min;

    fibheap_node *tmp = min1->right;
    min1->right = min2->right;
    min2->right->left = min1;
    min2->right = tmp;
    tmp->left = min2;

    if(min2->key < min1->key)
        heap1->min = min2;

    heap1->size += heap2->size;

    free(heap2);
    return heap1;
}


// Уменьшение ключа
static void fibheap_cut(fibheap *heap, fibheap_node *node, fibheap_node *parent){
    if(node->right == node)
        parent->child = NULL;
    else{
        node->left->right = node->right;
        node->right->left = node->left;
        if(parent->child == node)
            parent->child = node->right;
    }
    parent->degree--;

    node->parent = NULL;
    node->mark = false;
    node->left = node;
    node->right = node;
    fibheap_add_to_root_list(heap, node);

    if(node->key < heap->min->key)
        heap->min = node;
}

static void fibheap_cascading_cut(fibheap *heap, fibheap_node *node){
    fibheap_node *parent = node->parent;
    if(parent != NULL){
        if(!node->mark)
            node->mark = true;
        else{
            fibheap_cut(heap, node, parent);
            fibheap_cascading_cut(heap, parent);
        }
    }
}

fibheap *fibheap_decrease_key(fibheap *heap, fibheap_node *node, int newkey){
    if(heap == NULL || node == NULL)
        return NULL;

    if(newkey >= node->key)
        return heap;

    node->key = newkey;
    fibheap_node *parent = node->parent;

    if(parent != NULL && node->key < parent->key){
        fibheap_cut(heap, node, parent);
        fibheap_cascading_cut(heap, parent);
    }

    if(node->key < heap->min->key)
        heap->min = node;

    return heap;
}


// Удаление
static fibheap_node *fibheap_find_node_recursive(fibheap_node *root, int key) {
    if(root == NULL)
        return NULL;
    
    fibheap_node *start = root;
    fibheap_node *current = start;
    do{
        if (current->key == key)
            return current;

        if (current->child != NULL) {
            fibheap_node *found = fibheap_find_node_recursive(current->child, key);
            if (found != NULL)
                return found;
        }
        current = current->right;
    } while (current != start);
    
    return NULL;
}

static fibheap_node *fibheap_find_node(fibheap *heap, int key) {
    if (heap == NULL || heap->min == NULL)
        return NULL;
    return fibheap_find_node_recursive(heap->min, key);
}

fibheap *fibheap_delete(fibheap *heap, int key) {
    if (heap == NULL || heap->min == NULL)
        return NULL;

    fibheap_node *node = fibheap_find_node(heap, key);
    if (node == NULL)
        return NULL;

    fibheap_decrease_key(heap, node, INT_MIN);
    return fibheap_extractmin(heap);
}


// Вывод
void fibheap_print_recursive(fibheap_node *node, int level) {
    if (node == NULL)
        return;
    
    fibheap_node *start = node;
    fibheap_node *current = start;
    do {
        for (int i = 0; i < level; i++) printf("    ");
        printf("[key=%d, deg=%zu, mark=%d] value=\"%s\"\n", 
               current->key, current->degree, current->mark, 
               current->value ? current->value : "(null)");
        
        if (current->child != NULL)
            fibheap_print_recursive(current->child, level + 1);
        current = current->right;
    } while (current != start);
}

void fibheap_print(const fibheap *heap) {
    if (heap == NULL || heap->min == NULL) {
        printf("fibheap: (пусто)\n");
        return;
    }
    printf("fibheap (size=%zu):\n", heap->size);
    fibheap_print_recursive(heap->min, 0);
}

// Дополнительные
fibheap_node* create_node(int key) {
    fibheap_node *node = (fibheap_node*)malloc(sizeof(fibheap_node));
    node->key = key;
    node->value = NULL;
    node->degree = 0;
    node->mark = false;
    node->parent = NULL;
    node->child = NULL;
    node->left = node;
    node->right = node;
    return node;
}

void add_to_ring(fibheap_node **head, fibheap_node *node) {
    if (*head == NULL) {
        *head = node;
        node->left = node;
        node->right = node;
    } else {
        node->right = *head;
        node->left = (*head)->left;
        (*head)->left->right = node;
        (*head)->left = node;
    }
}

void set_parent(fibheap_node *parent, fibheap_node *child) {
    child->parent = parent;
    parent->child = child;
    parent->degree++;
}

