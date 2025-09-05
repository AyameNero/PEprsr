#ifndef INCLUDE_PE_PRSR
#define INCLUDE_PE_PRSR
#define _CRT_SECURE_NO_WARNINGS

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <io.h>

enum error_code{
    SUCCESS = 0,
    ERR_NOT_OPEN = 1,
    ERR_POS = 2,
    ERR_ALLOC = 3,
    ERR_READ = 4,
    ERR_SIZE = 5,
};

void* read_file(const char* filename, size_t* out_size);
PIMAGE_DOS_HEADER get_dos_header(void* file_ptr, size_t* file_size, LONG* e_lfanew);
PIMAGE_FILE_HEADER get_coff_header(void* file_ptr, size_t* file_size, LONG* e_lfanew);

#endif // INCLUDE_PE_PRSR


