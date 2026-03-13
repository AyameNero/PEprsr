#include "include.h"


void print_err_message(int err_code){
	switch (err_code) {
	case ERR_NOT_OPEN:
		printf("file not opened\n");
		break;
	case ERR_POS:
		printf("error position file\n");
		break;
	case ERR_ALLOC:
		printf("error allocation memory\n");
		break;
	case ERR_READ:
		printf("error of read file\n");
		break;
	case ERR_SIZE:
		printf("error of size file\n");
		break;
	}
}

static void* cleanup(FILE* file, void* buffer, size_t* out_size, int err_code) {
	if (file) fclose(file);
	if (buffer) free(buffer);
	if (out_size) *out_size = 0;
	print_err_message(err_code);
	return NULL;
}

void* read_file(const char* filename, size_t* out_size){
	if (!out_size)
		return NULL;
	FILE* file = fopen(filename, "rb");
	if (!file)
		return cleanup(file, NULL, out_size, ERR_NOT_OPEN);
	if (_fseeki64(file, 0, SEEK_END) != 0)
		return cleanup(file, NULL, out_size, ERR_POS);

	__int64 file_size = _ftelli64(file);
	
	if (file_size < 0)
		return cleanup(file, NULL, out_size, ERR_POS);
	
	_fseeki64(file, 0, SEEK_SET);

	if (file_size > SIZE_MAX)
		return cleanup(file, NULL, out_size, ERR_SIZE);

	void* buffer;
	size_t buffer_size = (size_t)file_size;
	buffer = (buffer_size == 0) ? malloc(1) : malloc(buffer_size);

	if (!buffer)
		return cleanup(file, NULL, out_size, ERR_ALLOC);

	size_t read_size = fread(buffer, 1, buffer_size, file);
	
	if (read_size != buffer_size)
		return cleanup(file, buffer, out_size, ERR_READ);

	fclose(file);
	*out_size = buffer_size;
	return buffer;
}


PIMAGE_FILE_HEADER get_coff_header(void* file_ptr, size_t* file_size, LONG* e_lfanew){
	if (!file_ptr || !file_size || !e_lfanew)
		return NULL;
	if (*e_lfanew < 0 || ((size_t)*e_lfanew) + sizeof(DWORD) > *file_size)
		return NULL;
	DWORD* pe_sign = (DWORD*)((BYTE*)file_ptr + *e_lfanew);
	if (*pe_sign != IMAGE_NT_SIGNATURE)
		return NULL;
	PIMAGE_FILE_HEADER coff_header = (PIMAGE_FILE_HEADER)((BYTE*)pe_sign + sizeof(DWORD));
	if ((BYTE*)coff_header + sizeof(IMAGE_FILE_HEADER) > (BYTE*)file_ptr + *file_size)
		return NULL;
	return coff_header;
}

PIMAGE_DOS_HEADER get_dos_header(void* file_ptr, size_t* file_size, LONG* e_lfanew){
	if (!file_ptr || !file_size || !e_lfanew)
		return NULL;
	if (*file_size < sizeof(IMAGE_DOS_HEADER))
		return NULL;
	PIMAGE_DOS_HEADER dos_header = (PIMAGE_DOS_HEADER)file_ptr;
	if (dos_header->e_magic != IMAGE_DOS_SIGNATURE)
		return NULL;
	*e_lfanew = dos_header->e_lfanew;
	return dos_header;
}

PIMAGE_OPTIONAL_HEADER get_optional_header(void* file_ptr, size_t* file_size, PIMAGE_FILE_HEADER coff) {
	if (!file_ptr || !coff || !file_size)
		return NULL;
	BYTE* base = (BYTE*)file_ptr;
	BYTE* end = base + *file_size;
	BYTE* opt_ptr = (BYTE*)coff + sizeof(IMAGE_FILE_HEADER);
	if (opt_ptr > end)
		return NULL;
	if (coff->SizeOfOptionalHeader == 0)
		return NULL;
	if ((size_t)(end - opt_ptr) < coff->SizeOfOptionalHeader)
		return NULL;
	PIMAGE_OPTIONAL_HEADER opt = (PIMAGE_OPTIONAL_HEADER)opt_ptr;
	if (opt->Magic != IMAGE_NT_OPTIONAL_HDR32_MAGIC &&
		opt->Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC)
		return NULL;
	return opt;
}
