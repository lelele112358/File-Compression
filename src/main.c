//***************************************************************
// File: main.c
// Description:
//   Command-line interface for File Compression Utility.
//***************************************************************

#include <stdio.h>
#include <string.h>
#include "Huffman.h"

//***************************************************************
// Function: print_usage
// Parameters:
//   const char* prog - program name
// Output:
//   None
//***************************************************************
static void print_usage(const char* prog) {
    fprintf(stderr,
        "Usage:\n"
        "  %s compress   -i <input> -o <output.huf>\n"
        "  %s decompress -i <input.huf> -o <output>\n",
        prog, prog
    );
}

//***************************************************************
// Function: parse_args
// Parameters:
//   int argc - argument count
//   char** argv - argument vector
//   const char** mode - output mode string
//   const char** in_path - output input path
//   const char** out_path - output output path
// Output:
//   true if parsed successfully
//***************************************************************
static bool parse_args(int argc, char** argv, const char** mode,
                       const char** in_path, const char** out_path) {
    *mode = NULL;
    *in_path = NULL;
    *out_path = NULL;

    if (argc < 2) return false;
    *mode = argv[1];

    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "-i") == 0 && i + 1 < argc) {
            *in_path = argv[++i];
        } else if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            *out_path = argv[++i];
        } else {
            return false;
        }
    }

    return (*mode && *in_path && *out_path);
}

//***************************************************************
// Function: main
// Parameters:
//   int argc - argument count
//   char** argv - argument vector
// Output:
//   0 on success, non-zero on failure
//***************************************************************
int main(int argc, char** argv) {
    const char* mode = NULL;
    const char* in_path = NULL;
    const char* out_path = NULL;

    if (!parse_args(argc, argv, &mode, &in_path, &out_path)) {
        print_usage(argv[0]);
        return 1;
    }

    if (strcmp(mode, "compress") == 0) {
        if (!huffman_compress(in_path, out_path)) {
            fprintf(stderr, "Error: compression failed.\n");
            return 2;
        }
        return 0;
    }

    if (strcmp(mode, "decompress") == 0) {
        if (!huffman_decompress(in_path, out_path)) {
            fprintf(stderr, "Error: decompression failed.\n");
            return 2;
        }
        return 0;
    }

    print_usage(argv[0]);
    return 1;
}
