//***************************************************************
// File: BitIO.c
// Description:
//   Implementation of bit-level I/O.
//***************************************************************

#include "BitIO.h"

//***************************************************************
// Function: bitwriter_init
// Parameters:
//   BitWriter* bw - writer to initialize
//   FILE* file - output file
// Output:
//   None
//***************************************************************
void bitwriter_init(BitWriter* bw, FILE* file) {
    bw->file = file;
    bw->buffer = 0;
    bw->count = 0;
}

//***************************************************************
// Function: bitwriter_write_bit
// Parameters:
//   BitWriter* bw - writer
//   int bit - 0 or 1
// Output:
//   true if successful, false otherwise
// Notes:
//   - Flushes one byte when 8 bits are accumulated
//***************************************************************
bool bitwriter_write_bit(BitWriter* bw, int bit) {
    bw->buffer = (uint8_t)((bw->buffer << 1) | (bit & 1));
    bw->count++;

    if (bw->count == 8) {
        if (fputc(bw->buffer, bw->file) == EOF) return false;
        bw->buffer = 0;
        bw->count = 0;
    }
    return true;
}

//***************************************************************
// Function: bitwriter_write_bits
// Parameters:
//   BitWriter* bw - writer
//   uint64_t bits - bit pattern (low bits used)
//   uint8_t count - number of bits to write
// Output:
//   true if successful
// Notes:
//   - Writes from most significant to least within the `count` range
//***************************************************************
bool bitwriter_write_bits(BitWriter* bw, uint64_t bits, uint8_t count) {
    if (count == 0) return true;
    for (int i = (int)count - 1; i >= 0; i--) {
        int b = (int)((bits >> i) & 1ULL);
        if (!bitwriter_write_bit(bw, b)) return false;
    }
    return true;
}

//***************************************************************
// Function: bitwriter_flush
// Parameters:
//   BitWriter* bw - writer
// Output:
//   true if successful
// Notes:
//   - Pads remaining bits with zeros
//***************************************************************
bool bitwriter_flush(BitWriter* bw) {
    if (bw->count == 0) return true;

    bw->buffer <<= (8 - bw->count);
    if (fputc(bw->buffer, bw->file) == EOF) return false;

    bw->buffer = 0;
    bw->count = 0;
    return true;
}

//***************************************************************
// Function: bitreader_init
// Parameters:
//   BitReader* br - reader to initialize
//   FILE* file - input file
// Output:
//   None
//***************************************************************
void bitreader_init(BitReader* br, FILE* file) {
    br->file = file;
    br->buffer = 0;
    br->position = 8;
    br->eof = false;
}

//***************************************************************
// Function: bitreader_read_bit
// Parameters:
//   BitReader* br - reader
//   int* bit - output bit
// Output:
//   true if bit read, false on EOF or error
//***************************************************************
bool bitreader_read_bit(BitReader* br, int* bit) {
    if (br->eof) return false;

    if (br->position >= 8) {
        int c = fgetc(br->file);
        if (c == EOF) {
            br->eof = true;
            return false;
        }
        br->buffer = (uint8_t)c;
        br->position = 0;
    }

    int shift = 7 - br->position;
    *bit = (int)((br->buffer >> shift) & 1u);
    br->position++;
    return true;
}
