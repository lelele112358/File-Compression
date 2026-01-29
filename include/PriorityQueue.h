//***************************************************************
// File: PriorityQueue.h
// Description:
//   Min-heap priority queue for Huffman node construction.
//***************************************************************

#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include <stddef.h>
#include <stdbool.h>

typedef struct HuffNode HuffNode;

typedef struct {
    HuffNode** data;
    size_t size;
    size_t cap;
} MinHeap;

//***************************************************************
// Function: heap_init
// Parameters:
//   MinHeap* h - heap
// Output:
//   None
//***************************************************************
void heap_init(MinHeap* h);

//***************************************************************
// Function: heap_free
// Parameters:
//   MinHeap* h - heap
// Output:
//   None
// Notes:
//   - Frees heap array only (not node pointers)
//***************************************************************
void heap_free(MinHeap* h);

//***************************************************************
// Function: heap_push
// Parameters:
//   MinHeap* h - heap
//   HuffNode* node - node to push
// Output:
//   true if successful
//***************************************************************
bool heap_push(MinHeap* h, HuffNode* node);

//***************************************************************
// Function: heap_pop
// Parameters:
//   MinHeap* h - heap
// Output:
//   HuffNode* minimum node or NULL if empty
//***************************************************************
HuffNode* heap_pop(MinHeap* h);

#endif
