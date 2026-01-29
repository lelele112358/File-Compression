//***************************************************************
// File: PriorityQueue.c
// Description:
//   Implements a min-heap used to build Huffman trees.
//***************************************************************

#include "PriorityQueue.h"
#include "Huffman.h"
#include <stdlib.h>

//***************************************************************
// Function: node_less
// Parameters:
//   const HuffNode* a - first node
//   const HuffNode* b - second node
// Output:
//   true if a should come before b
// Notes:
//   - Break ties using symbol for determinism
//***************************************************************
static bool node_less(const HuffNode* a, const HuffNode* b) {
    if (a->freq != b->freq) return a->freq < b->freq;
    return a->symbol < b->symbol;
}

//***************************************************************
// Function: heap_init
// Parameters:
//   MinHeap* h - heap
// Output:
//   None
//***************************************************************
void heap_init(MinHeap* h) {
    h->data = NULL;
    h->size = 0;
    h->cap = 0;
}

//***************************************************************
// Function: heap_free
// Parameters:
//   MinHeap* h - heap
// Output:
//   None
// Notes:
//   - Frees heap storage only, not nodes
//***************************************************************
void heap_free(MinHeap* h) {
    free(h->data);
    h->data = NULL;
    h->size = 0;
    h->cap = 0;
}

//***************************************************************
// Function: heap_ensure_cap
// Parameters:
//   MinHeap* h - heap
//   size_t need - required capacity
// Output:
//   true if successful
//***************************************************************
static bool heap_ensure_cap(MinHeap* h, size_t need) {
    if (h->cap >= need) return true;

    size_t new_cap = (h->cap == 0) ? 16 : h->cap * 2;
    while (new_cap < need) new_cap *= 2;

    HuffNode** nd = (HuffNode**)realloc(h->data, new_cap * sizeof(HuffNode*));
    if (!nd) return false;

    h->data = nd;
    h->cap = new_cap;
    return true;
}

//***************************************************************
// Function: heap_sift_up
// Parameters:
//   MinHeap* h - heap
//   size_t i - index to sift up
// Output:
//   None
//***************************************************************
static void heap_sift_up(MinHeap* h, size_t i) {
    while (i > 0) {
        size_t p = (i - 1) / 2;
        if (!node_less(h->data[i], h->data[p])) break;
        HuffNode* tmp = h->data[i];
        h->data[i] = h->data[p];
        h->data[p] = tmp;
        i = p;
    }
}

//***************************************************************
// Function: heap_sift_down
// Parameters:
//   MinHeap* h - heap
//   size_t i - index to sift down
// Output:
//   None
//***************************************************************
static void heap_sift_down(MinHeap* h, size_t i) {
    while (1) {
        size_t l = 2 * i + 1;
        size_t r = 2 * i + 2;
        size_t m = i;

        if (l < h->size && node_less(h->data[l], h->data[m])) m = l;
        if (r < h->size && node_less(h->data[r], h->data[m])) m = r;

        if (m == i) break;

        HuffNode* tmp = h->data[i];
        h->data[i] = h->data[m];
        h->data[m] = tmp;
        i = m;
    }
}

//***************************************************************
// Function: heap_push
// Parameters:
//   MinHeap* h - heap
//   HuffNode* node - node to push
// Output:
//   true if successful
//***************************************************************
bool heap_push(MinHeap* h, HuffNode* node) {
    if (!heap_ensure_cap(h, h->size + 1)) return false;
    h->data[h->size] = node;
    heap_sift_up(h, h->size);
    h->size++;
    return true;
}

//***************************************************************
// Function: heap_pop
// Parameters:
//   MinHeap* h - heap
// Output:
//   HuffNode* smallest node or NULL if empty
//***************************************************************
HuffNode* heap_pop(MinHeap* h) {
    if (h->size == 0) return NULL;

    HuffNode* top = h->data[0];
    h->size--;

    if (h->size > 0) {
        h->data[0] = h->data[h->size];
        heap_sift_down(h, 0);
    }
    return top;
}
