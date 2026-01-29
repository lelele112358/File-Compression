//***************************************************************
// File: BitIO.h
// Description:
//   Bit-level input/output utilities for packed bitstreams.
//***************************************************************

#ifndef BITIO_H
#define BITIO_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    FILE* file;
    uint8_t buffer;
    uint8_t count;
} BitWriter;

typedef struct {
    FILE* file;
    uint8_t buffer;
    uint8_t position;
    bool eof;
} BitReader;

//***************************************************************
// Function: bitwriter_init
// Parameters:
//   BitWriter* bw - writer to initialize
//   FILE* file - output file
// Output:
//   None
//***************************************************************
void bitwriter_init(BitWriter* bw, FILE* file);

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
bool bitwriter_write_bit(BitWriter* bw, int bit);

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
bool bitwriter_write_bits(BitWriter* bw, uint64_t bits, uint8_t count);

//***************************************************************
// Function: bitwriter_flush
// Parameters:
//   BitWriter* bw - writer
// Output:
//   true if successful
// Notes:
//   - Pads remaining bits with zeros
//***************************************************************
bool bitwriter_flush(BitWriter* bw);

//***************************************************************
// Function: bitreader_init
// Parameters:
//   BitReader* br - reader to initialize
//   FILE* file - input file
// Output:
//   None
//***************************************************************
void bitreader_init(BitReader* br, FILE* file);

//***************************************************************
// Function: bitreader_read_bit
// Parameters:
//   BitReader* br - reader
//   int* bit - output bit
// Output:
//   true if bit read, false on EOF or error
//***************************************************************
bool bitreader_read_bit(BitReader* br, int* bit);

#endif
