//***************************************************************
// File: Huffman.h
// Description:
//   Huffman compression/decompression interface.
//***************************************************************

#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <stdint.h>
#include <stdbool.h>

typedef struct HuffNode {
    uint32_t freq;
    uint16_t symbol;        // 0..255 for leaves, >=256 internal
    struct HuffNode* left;
    struct HuffNode* right;
} HuffNode;

typedef struct {
    uint64_t bits;
    uint8_t nbits;
    bool valid;
} HuffCode;

//***************************************************************
// Function: huffman_compress
// Parameters:
//   const char* input - input file path
//   const char* output - output .huf file path
// Output:
//   true if successful
//***************************************************************
bool huffman_compress(const char* input, const char* output);

//***************************************************************
// Function: huffman_decompress
// Parameters:
//   const char* input - input .huf file path
//   const char* output - output file path
// Output:
//   true if successful
//***************************************************************
bool huffman_decompress(const char* input, const char* output);

#endif
