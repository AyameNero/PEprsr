#include "include.h"



int main(int argc, char** argv){
	if (argc < 2) {
		printf("using: %s <filename>\n", argv[0]);
		return 1;
	}
	size_t size;
	void* data = read_file(argv[1], &size);
	if (data == NULL)
		return 1;
	printf("size file: %zu bytes\n", size);
	
	printf("Test DOS validation...\n");
	LONG lfanew = 0;
	
	PIMAGE_DOS_HEADER rt = get_dos_header(data, &size, &lfanew);

	int pass = (rt != NULL);
	printf("dos header: %s\n", pass ? "founded" : "not founded");

	if (pass) {
		print_dos_header(rt);
		printf("e_lfanew = 0x%X\n", lfanew);
		if (lfanew == 0) {
			free(data);
			return 0;
		}
		PIMAGE_FILE_HEADER coff = get_coff_header(data, &size, &lfanew);
		if (coff == NULL)
			printf("coff header not found or invalid\n");
		else {
			printf("coff header:\n");
			printf("\tMachine: 0x%X\n", coff->Machine);
			printf("\tNumberOfSections: %u\n", coff->NumberOfSections);
			time_t t = coff->TimeDateStamp;
			printf("\tTimeDateStamp: %s\n", ctime(&t));
			printf("\tPointerToSymbolTable: 0x%X\n", coff->PointerToSymbolTable);
			printf("\tNumberOfSymbols: %u\n", coff->NumberOfSymbols);
			printf("\tSizeOfOptionalHeader: %u\n", coff->SizeOfOptionalHeader);
			printf("\tCharacteristics: 0x%X\n", coff->Characteristics);

			PIMAGE_OPTIONAL_HEADER opt = (PIMAGE_OPTIONAL_HEADER)((BYTE*)coff + sizeof(IMAGE_FILE_HEADER));

			if ((BYTE*)opt + coff->SizeOfOptionalHeader <= (BYTE*)data + size)
				printf("\tMagic: 0x%X\n", opt->Magic);
			else
				printf("\tOptional header is outside file\n");
		}
	}

	free(data);
	return 0;
}