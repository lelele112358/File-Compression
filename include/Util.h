//***************************************************************
// File: Util.h
// Description:
//   Utilities for safe binary file I/O and little-endian encoding.
//***************************************************************

#ifndef UTIL_H
#define UTIL_H

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

//***************************************************************
// Function: util_write_u32_le
// Parameters:
//   FILE* f - output stream
//   uint32_t v - value to write
// Output:
//   true if successful
//***************************************************************
bool util_write_u32_le(FILE* f, uint32_t v);

//***************************************************************
// Function: util_write_u64_le
// Parameters:
//   FILE* f - output stream
//   uint64_t v - value to write
// Output:
//   true if successful
//***************************************************************
bool util_write_u64_le(FILE* f, uint64_t v);

//***************************************************************
// Function: util_read_u32_le
// Parameters:
//   FILE* f - input stream
//   uint32_t* out - output value
// Output:
//   true if successful
//***************************************************************
bool util_read_u32_le(FILE* f, uint32_t* out);

//***************************************************************
// Function: util_read_u64_le
// Parameters:
//   FILE* f - input stream
//   uint64_t* out - output value
// Output:
//   true if successful
//***************************************************************
bool util_read_u64_le(FILE* f, uint64_t* out);

//***************************************************************
// Function: util_read_all_bytes
// Parameters:
//   const char* path - file path
//   uint8_t** out_buf - allocated buffer (caller frees)
//   size_t* out_len - number of bytes read
// Output:
//   true if successful
//***************************************************************
bool util_read_all_bytes(const char* path, uint8_t** out_buf, size_t* out_len);

//***************************************************************
// Function: util_write_all_bytes
// Parameters:
//   const char* path - file path
//   const uint8_t* buf - bytes to write
//   size_t len - byte count
// Output:
//   true if successful
//***************************************************************
bool util_write_all_bytes(const char* path, const uint8_t* buf, size_t len);

#endif
