//***************************************************************
// File: Huffman.c
// Description:
//   Implements Huffman compression/decompression.
//   Output format:
//     - "HUF1" magic
//     - uint64 original size (LE)
//     - 256 x uint32 frequency table (LE)
//     - bitstream
//***************************************************************

#include "Huffman.h"
#include "PriorityQueue.h"
#include "BitIO.h"
#include "Util.h"

#include <stdlib.h>
#include <string.h>

#define HUF_MAGIC_0 'H'
#define HUF_MAGIC_1 'U'
#define HUF_MAGIC_2 'F'
#define HUF_MAGIC_3 '1'

//***************************************************************
// Function: huffnode_new
// Parameters:
//   uint32_t freq - frequency
//   uint16_t symbol - symbol value
//   HuffNode* left - left child
//   HuffNode* right - right child
// Output:
//   HuffNode* allocated node or NULL
//***************************************************************
static HuffNode* huffnode_new(uint32_t freq, uint16_t symbol, HuffNode* left, HuffNode* right) {
    HuffNode* n = (HuffNode*)calloc(1, sizeof(HuffNode));
    if (!n) return NULL;
    n->freq = freq;
    n->symbol = symbol;
    n->left = left;
    n->right = right;
    return n;
}

//***************************************************************
// Function: hufftree_free
// Parameters:
//   HuffNode* root - tree root
// Output:
//   None
//***************************************************************
static void hufftree_free(HuffNode* root) {
    if (!root) return;
    hufftree_free(root->left);
    hufftree_free(root->right);
    free(root);
}

//***************************************************************
// Function: hufftree_build
// Parameters:
//   const uint32_t freq[256] - frequency table
// Output:
//   HuffNode* root or NULL on failure/empty
// Notes:
//   - If there is exactly one symbol, creates a root with one child
//***************************************************************
static HuffNode* hufftree_build(const uint32_t freq[256]) {
    MinHeap heap;
    heap_init(&heap);

    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            HuffNode* leaf = huffnode_new(freq[i], (uint16_t)i, NULL, NULL);
            if (!leaf || !heap_push(&heap, leaf)) {
                hufftree_free(leaf);
                while (heap.size) hufftree_free(heap_pop(&heap));
                heap_free(&heap);
                return NULL;
            }
        }
    }

    if (heap.size == 0) {
        heap_free(&heap);
        return NULL;
    }

    if (heap.size == 1) {
        HuffNode* only = heap_pop(&heap);
        HuffNode* root = huffnode_new(only->freq, 256, only, NULL);
        heap_free(&heap);
        return root;
    }

    uint16_t internal = 256;
    while (heap.size > 1) {
        HuffNode* a = heap_pop(&heap);
        HuffNode* b = heap_pop(&heap);
        HuffNode* p = huffnode_new(a->freq + b->freq, internal++, a, b);
        if (!p || !heap_push(&heap, p)) {
            hufftree_free(p);
            hufftree_free(a);
            hufftree_free(b);
            while (heap.size) hufftree_free(heap_pop(&heap));
            heap_free(&heap);
            return NULL;
        }
    }

    HuffNode* root = heap_pop(&heap);
    heap_free(&heap);
    return root;
}

//***************************************************************
// Function: codes_init
// Parameters:
//   HuffCode codes[256] - code table
// Output:
//   None
//***************************************************************
static void codes_init(HuffCode codes[256]) {
    for (int i = 0; i < 256; i++) {
        codes[i].bits = 0;
        codes[i].nbits = 0;
        codes[i].valid = false;
    }
}

//***************************************************************
// Function: codes_build_dfs
// Parameters:
//   HuffNode* node - current node
//   HuffCode codes[256] - table to fill
//   uint64_t bits - accumulated bits
//   uint8_t nbits - accumulated length
// Output:
//   None
// Notes:
//   - For a single-symbol tree, ensures at least 1 bit code
//***************************************************************
static void codes_build_dfs(HuffNode* node, HuffCode codes[256], uint64_t bits, uint8_t nbits) {
    if (!node) return;

    bool is_leaf = (node->left == NULL && node->right == NULL);
    if (is_leaf && node->symbol < 256) {
        if (nbits == 0) { bits = 0; nbits = 1; }
        codes[node->symbol].bits = bits;
        codes[node->symbol].nbits = nbits;
        codes[node->symbol].valid = true;
        return;
    }

    codes_build_dfs(node->left,  codes, (bits << 1) | 0ULL, (uint8_t)(nbits + 1));
    codes_build_dfs(node->right, codes, (bits << 1) | 1ULL, (uint8_t)(nbits + 1));
}

//***************************************************************
// Function: codes_build
// Parameters:
//   HuffNode* root - tree root
//   HuffCode codes[256] - output table
// Output:
//   None
//***************************************************************
static void codes_build(HuffNode* root, HuffCode codes[256]) {
    codes_init(codes);
    codes_build_dfs(root, codes, 0ULL, 0);
}

//***************************************************************
// Function: write_header
// Parameters:
//   FILE* out - output stream
//   uint64_t original_size - original bytes count
//   const uint32_t freq[256] - frequency table
// Output:
//   true if successful
//***************************************************************
static bool write_header(FILE* out, uint64_t original_size, const uint32_t freq[256]) {
    uint8_t magic[4] = {HUF_MAGIC_0, HUF_MAGIC_1, HUF_MAGIC_2, HUF_MAGIC_3};
    if (fwrite(magic, 1, 4, out) != 4) return false;
    if (!util_write_u64_le(out, original_size)) return false;

    for (int i = 0; i < 256; i++) {
        if (!util_write_u32_le(out, freq[i])) return false;
    }
    return true;
}

//***************************************************************
// Function: read_header
// Parameters:
//   FILE* in - input stream
//   uint64_t* original_size - output original size
//   uint32_t freq[256] - output frequency table
// Output:
//   true if successful
//***************************************************************
static bool read_header(FILE* in, uint64_t* original_size, uint32_t freq[256]) {
    uint8_t magic[4];
    if (fread(magic, 1, 4, in) != 4) return false;

    if (magic[0] != HUF_MAGIC_0 || magic[1] != HUF_MAGIC_1 ||
        magic[2] != HUF_MAGIC_2 || magic[3] != HUF_MAGIC_3) {
        return false;
    }

    if (!util_read_u64_le(in, original_size)) return false;

    for (int i = 0; i < 256; i++) {
        if (!util_read_u32_le(in, &freq[i])) return false;
    }
    return true;
}

//***************************************************************
// Function: huffman_compress
// Parameters:
//   const char* input - input file path
//   const char* output - output .huf path
// Output:
//   true if successful
//***************************************************************
bool huffman_compress(const char* input, const char* output) {
    uint8_t* data = NULL;
    size_t len = 0;

    if (!util_read_all_bytes(input, &data, &len)) return false;

    uint32_t freq[256] = {0};
    for (size_t i = 0; i < len; i++) freq[data[i]]++;

    FILE* out = fopen(output, "wb");
    if (!out) { free(data); return false; }

    if (len == 0) {
        bool ok = write_header(out, 0, freq);
        fclose(out);
        free(data);
        return ok;
    }

    HuffNode* root = hufftree_build(freq);
    if (!root) { fclose(out); free(data); return false; }

    HuffCode codes[256];
    codes_build(root, codes);

    if (!write_header(out, (uint64_t)len, freq)) {
        hufftree_free(root);
        fclose(out);
        free(data);
        return false;
    }

    BitWriter bw;
    bitwriter_init(&bw, out);

    for (size_t i = 0; i < len; i++) {
        HuffCode c = codes[data[i]];
        if (!c.valid) {
            hufftree_free(root);
            fclose(out);
            free(data);
            return false;
        }
        if (!bitwriter_write_bits(&bw, c.bits, c.nbits)) {
            hufftree_free(root);
            fclose(out);
            free(data);
            return false;
        }
    }

    bool ok = bitwriter_flush(&bw);
    hufftree_free(root);
    fclose(out);
    free(data);
    return ok;
}

//***************************************************************
// Function: huffman_decompress
// Parameters:
//   const char* input - input .huf path
//   const char* output - output file path
// Output:
//   true if successful
// Notes:
//   - Uses original_size to stop decoding exactly
//***************************************************************
bool huffman_decompress(const char* input, const char* output) {
    FILE* in = fopen(input, "rb");
    if (!in) return false;

    uint64_t original_size = 0;
    uint32_t freq[256] = {0};

    if (!read_header(in, &original_size, freq)) {
        fclose(in);
        return false;
    }

    if (original_size == 0) {
        fclose(in);
        return util_write_all_bytes(output, NULL, 0);
    }

    HuffNode* root = hufftree_build(freq);
    if (!root) { fclose(in); return false; }

    FILE* out = fopen(output, "wb");
    if (!out) { hufftree_free(root); fclose(in); return false; }

    BitReader br;
    bitreader_init(&br, in);

    HuffNode* cur = root;
    uint64_t written = 0;

    while (written < original_size) {
        while (cur->left || cur->right) {
            int bit = 0;
            if (!bitreader_read_bit(&br, &bit)) {
                hufftree_free(root);
                fclose(in);
                fclose(out);
                return false;
            }
            cur = (bit == 0) ? cur->left : cur->right;
            if (!cur) {
                hufftree_free(root);
                fclose(in);
                fclose(out);
                return false;
            }
        }

        if (fputc((uint8_t)cur->symbol, out) == EOF) {
            hufftree_free(root);
            fclose(in);
            fclose(out);
            return false;
        }

        written++;
        cur = root;
    }

    hufftree_free(root);
    fclose(in);
    fclose(out);
    return true;
}
