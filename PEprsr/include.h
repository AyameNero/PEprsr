#pragma once
#ifndef INCLUDE_PE_PRSR
#define INCLUDE_PE_PRSR
#define _CRT_SECURE_NO_WARNINGS

#include <Windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <io.h>
#include <time.h>

typedef enum pe_error_code {
    PE_SUCCESS = 0,
    PE_ERR_NOT_OPEN = 1,
    PE_ERR_POS = 2,
    PE_ERR_ALLOC = 3,
    PE_ERR_READ = 4,
    PE_ERR_SIZE = 5
} pe_error_code;


typedef struct {
    void*                   file_ptr;
    HANDLE                  mapping;
    LPVOID                  base_address;
    size_t                  file_size;
    PIMAGE_DOS_HEADER       dos;
    PIMAGE_FILE_HEADER      coff;
    PIMAGE_OPTIONAL_HEADER  opt;
    PIMAGE_SECTION_HEADER   sections;
} pe_ctx_t;

void* read_file(const char* filename, size_t* out_size);
PIMAGE_DOS_HEADER get_dos_header(void* file_ptr, size_t* file_size, LONG* e_lfanew);
PIMAGE_FILE_HEADER get_coff_header(void* file_ptr, size_t* file_size, LONG* e_lfanew);
PIMAGE_OPTIONAL_HEADER get_optional_header(void* file_ptr, size_t* file_size, PIMAGE_FILE_HEADER coff);
pe_ctx_t* parse_file(const char* filename);
int free_parsing_file(pe_ctx_t* parsing_file);

void print_dos_header(PIMAGE_DOS_HEADER dos_header);

#endif