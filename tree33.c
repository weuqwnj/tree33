```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define DATA_SIZE 1000
#define RAND_RANGE 10000

typedef struct BSTNode {
    int key;
    struct BSTNode* left;
    struct BSTNode* right;
} BSTNode;

typedef struct AVLNode {
    int key;
    struct AVLNode* left;
    struct AVLNode* right;
    int height;
} AVLNode;

void free_bst(BSTNode* root);
void free_avl(AVLNode* root);
bool is_avl_balanced(AVLNode* root);
BSTNode* bst_create_node(int key);
BSTNode* bst_insert(BSTNode* root, int key);
int bst_search(BSTNode* root, int key, int* comp_count);
AVLNode* avl_create_node(int key);
int height(AVLNode* node);
int max(int a, int b);
AVLNode* right_rotate(AVLNode* y);
AVLNode* left_rotate(AVLNode* x);
int get_balance(AVLNode* node);
AVLNode* avl_insert(AVLNode* node, int key);
int avl_search(AVLNode* root, int key, int* comp_count);
int array_search(int* arr, int size, int key, int* comp_count);
void shuffle(int* arr, int n);
void generate_unique_rand(int* arr, int n, int range);
void generate_sorted_array(int* arr, int n);
void generate_reverse_sorted_array(int* arr, int n);
void generate_custom_pattern(int* arr, int n);

void free_bst(BSTNode* root) {
    if(!root) return;
    free_bst(root->left);
    free_bst(root->right);
    free(root);
}

void free_avl(AVLNode* root) {
    if(!root) return;
    free_avl(root->left);
    free_avl(root->right);
    free(root);
}

bool is_avl_balanced(AVLNode* root) {
    if (!root) return true;
    int balance = get_balance(root);
    if (balance > 1 || balance < -1) return false;
    return is_avl_balanced(root->left) && is_avl_balanced(root->right);
}

BSTNode* bst_create_node(int key) {
    BSTNode* newNode = (BSTNode*)malloc(sizeof(BSTNode));
    if (!newNode) {
        fprintf(stderr, "bst_create_node: Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    newNode->key = key;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

BSTNode* bst_insert(BSTNode* root, int key) {
    if (!root) return bst_create_node(key);
    if (key < root->key) root->left = bst_insert(root->left, key);
    else if(key > root->key) root->right = bst_insert(root->right, key);
    return root;
}

int bst_search(BSTNode* root, int key, int* comp_count) {
    if (!root) {
        (*comp_count)++;
        return 0;
    }
    (*comp_count)++;
    if (key == root->key) return 1;
    else if (key < root->key) return bst_search(root->left, key, comp_count);
    else return bst_search(root->right, key, comp_count);
}

int height(AVLNode* node) {
    return node ? node->height : 0;
}

int max(int a, int b) {
    return a > b ? a : b;
}

AVLNode* avl_create_node(int key) {
    AVLNode* newNode = (AVLNode*)malloc(sizeof(AVLNode));
    if (!newNode) {
        fprintf(stderr, "avl_create_node: Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    newNode->key = key;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->height = 1;
    return newNode;
}

AVLNode* right_rotate(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = max(height(y->left), height(y->right)) +1;
    x->height = max(height(x->left), height(x->right)) +1;
    return x;
}

AVLNode* left_rotate(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max(height(x->left), height(x->right)) +1;
    y->height = max(height(y->left), height(y->right)) +1;
    return y;
}

int get_balance(AVLNode* node) {
    if(!node) return 0;
    return height(node->left) - height(node->right);
}

AVLNode* avl_insert(AVLNode* node, int key) {
    if (!node) return avl_create_node(key);
    if (key < node->key)
        node->left = avl_insert(node->left, key);
    else if (key > node->key)
        node->right = avl_insert(node->right, key);
    else
        return node;
    node->height = 1 + max(height(node->left), height(node->right));
    int balance = get_balance(node);
    if (balance > 1 && key < node->left->key)
        return right_rotate(node);
    if (balance < -1 && key > node->right->key)
        return left_rotate(node);
    if (balance > 1 && key > node->left->key) {
        node->left = left_rotate(node->left);
        return right_rotate(node);
    }
    if (balance < -1 && key < node->right->key) {
        node->right = right_rotate(node->right);
        return left_rotate(node);
    }
    return node;
}

int avl_search(AVLNode* root, int key, int* comp_count) {
    if(!root) {
        (*comp_count)++;
        return 0;
    }
    (*comp_count)++;
    if(key == root->key) return 1;
    else if(key < root->key) return avl_search(root->left, key, comp_count);
    else return avl_search(root->right, key, comp_count);
}

int array_search(int* arr, int size, int key, int* comp_count) {
    for(int i = 0; i < size; i++) {
        (*comp_count)++;
        if(arr[i] == key) return 1;
    }
    return 0;
}

void swap(int* a, int* b) {
    int tmp = *a; *a = *b; *b = tmp;
}

void shuffle(int* arr, int n) {
    for(int i = n - 1; i > 0; i--) {
        int r = rand() % (i + 1);
        swap(&arr[i], &arr[r]);
    }
}

void generate_unique_rand(int* arr, int n, int range) {
    if(range < n) {
        fprintf(stderr, "Error: range must be >= n for unique values\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < range; i++) arr[i] = i;
    shuffle(arr, range);
}

void generate_sorted_array(int* arr, int n) {
    for(int i = 0; i < n; i++) arr[i] = i;
}

void generate_reverse_sorted_array(int* arr, int n) {
    for(int i = 0; i < n; i++) arr[i] = n - 1 - i;
}

void generate_custom_pattern(int* arr, int n) {
    for(int i = 0; i < n; i++) {
        arr[i] = i * ( (i % 2) + 2);
    }
}

int main() {
    srand((unsigned)time(NULL));
    int search_keys[DATA_SIZE];
    int data[DATA_SIZE];
    int pool[RAND_RANGE];
    for (int i = 0; i < DATA_SIZE; i++) {
        search_keys[i] = rand() % RAND_RANGE;
    }
    const char* data_names[] = {
        "Random unique 0~9999",
        "Sorted 0~999",
        "Reverse sorted 999~0",
        "Custom pattern"
    };
    for (int d = 0; d < 4; d++) {
        BSTNode* bst_root = NULL;
        AVLNode* avl_root = NULL;
        switch (d) {
            case 0:
                generate_unique_rand(pool, RAND_RANGE, RAND_RANGE);
                for(int i = 0; i < DATA_SIZE; i++) data[i] = pool[i];
                break;
            case 1:
                generate_sorted_array(data, DATA_SIZE);
                break;
            case 2:
                generate_reverse_sorted_array(data, DATA_SIZE);
                break;
            case 3:
                generate_custom_pattern(data, DATA_SIZE);
                break;
        }
        for (int i = 0; i < DATA_SIZE; i++) {
            bst_root = bst_insert(bst_root, data[i]);
            avl_root = avl_insert(avl_root, data[i]);
        }
        long long total_array_comp = 0;
        long long total_bst_comp = 0;
        long long total_avl_comp = 0;
        for (int i = 0; i < DATA_SIZE; i++) {
            int comp_count = 0;
            array_search(data, DATA_SIZE, search_keys[i], &comp_count);
            total_array_comp += comp_count;
            comp_count = 0;
            bst_search(bst_root, search_keys[i], &comp_count);
            total_bst_comp += comp_count;
            comp_count = 0;
            avl_search(avl_root, search_keys[i], &comp_count);
            total_avl_comp += comp_count;
        }
        bool balanced = is_avl_balanced(avl_root);
        printf("==== 데이터: %s ====\n", data_names[d]);
        printf("Array: 평균 탐색 비교 횟수 = %.2f\n", (double)total_array_comp / DATA_SIZE);
        printf("BST: 평균 탐색 비교 횟수 = %.2f\n", (double)total_bst_comp / DATA_SIZE);
        printf("AVL: 평균 탐색 비교 횟수 = %.2f (균형 %s)\n\n", (double)total_avl_comp / DATA_SIZE, balanced ? "유지됨" : "손상됨");
        free_bst(bst_root);
        free_avl(avl_root);
    }
    return 0;
}
```