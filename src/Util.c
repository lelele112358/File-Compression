//***************************************************************
// File: Util.c
// Description:
//   Implements safe file I/O and endian-stable helpers.
//***************************************************************

#include "Util.h"
#include <stdlib.h>

//***************************************************************
// Function: util_write_u32_le
// Parameters:
//   FILE* f - output stream
//   uint32_t v - value to write
// Output:
//   true if successful
//***************************************************************
bool util_write_u32_le(FILE* f, uint32_t v) {
    uint8_t b[4];
    b[0] = (uint8_t)(v & 0xFFu);
    b[1] = (uint8_t)((v >> 8) & 0xFFu);
    b[2] = (uint8_t)((v >> 16) & 0xFFu);
    b[3] = (uint8_t)((v >> 24) & 0xFFu);
    return fwrite(b, 1, 4, f) == 4;
}

//***************************************************************
// Function: util_write_u64_le
// Parameters:
//   FILE* f - output stream
//   uint64_t v - value to write
// Output:
//   true if successful
//***************************************************************
bool util_write_u64_le(FILE* f, uint64_t v) {
    uint8_t b[8];
    for (int i = 0; i < 8; i++) b[i] = (uint8_t)((v >> (8 * i)) & 0xFFu);
    return fwrite(b, 1, 8, f) == 8;
}

//***************************************************************
// Function: util_read_u32_le
// Parameters:
//   FILE* f - input stream
//   uint32_t* out - output value
// Output:
//   true if successful
//***************************************************************
bool util_read_u32_le(FILE* f, uint32_t* out) {
    uint8_t b[4];
    if (fread(b, 1, 4, f) != 4) return false;
    *out = (uint32_t)b[0]
         | ((uint32_t)b[1] << 8)
         | ((uint32_t)b[2] << 16)
         | ((uint32_t)b[3] << 24);
    return true;
}

//***************************************************************
// Function: util_read_u64_le
// Parameters:
//   FILE* f - input stream
//   uint64_t* out - output value
// Output:
//   true if successful
//***************************************************************
bool util_read_u64_le(FILE* f, uint64_t* out) {
    uint8_t b[8];
    if (fread(b, 1, 8, f) != 8) return false;
    uint64_t v = 0;
    for (int i = 0; i < 8; i++) v |= ((uint64_t)b[i] << (8 * i));
    *out = v;
    return true;
}

//***************************************************************
// Function: util_read_all_bytes
// Parameters:
//   const char* path - file path
//   uint8_t** out_buf - allocated buffer (caller frees)
//   size_t* out_len - number of bytes read
// Output:
//   true if successful
//***************************************************************
bool util_read_all_bytes(const char* path, uint8_t** out_buf, size_t* out_len) {
    *out_buf = NULL;
    *out_len = 0;

    FILE* f = fopen(path, "rb");
    if (!f) return false;

    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return false; }
    long sz = ftell(f);
    if (sz < 0) { fclose(f); return false; }
    if (fseek(f, 0, SEEK_SET) != 0) { fclose(f); return false; }

    size_t len = (size_t)sz;
    uint8_t* buf = (uint8_t*)malloc(len == 0 ? 1 : len);
    if (!buf) { fclose(f); return false; }

    if (len > 0 && fread(buf, 1, len, f) != len) {
        free(buf);
        fclose(f);
        return false;
    }

    fclose(f);
    *out_buf = buf;
    *out_len = len;
    return true;
}

//***************************************************************
// Function: util_write_all_bytes
// Parameters:
//   const char* path - file path
//   const uint8_t* buf - bytes to write
//   size_t len - byte count
// Output:
//   true if successful
//***************************************************************
bool util_write_all_bytes(const char* path, const uint8_t* buf, size_t len) {
    FILE* f = fopen(path, "wb");
    if (!f) return false;

    if (len > 0 && fwrite(buf, 1, len, f) != len) {
        fclose(f);
        return false;
    }

    fclose(f);
    return true;
}
