#include "include.h"

void print_dos_header(PIMAGE_DOS_HEADER dos_header) {
	if (dos_header == NULL)
		return;
	printf("Parsed dos header: \n");
	printf("\tBytes on last page of file: %d\n", dos_header->e_cblp);
	printf("\tPages in file: %d\n", dos_header->e_cp);
	printf("\tRelocations: %d\n", dos_header->e_crlc);
	printf("\tSize of header in paragraphs: %d\n", dos_header->e_cparhdr);
	printf("\tExtra paragraphs needed, minimum: %d, maximum: %d\n", dos_header->e_minalloc, dos_header->e_maxalloc);
	printf("\tInitial (relative) SS value: 0x%X\n", dos_header->e_ss);
	printf("\tInitial SP value: 0x%X\n", dos_header->e_sp);
	printf("\tChecksum: 0x%X\n", dos_header->e_csum);
	printf("\tInitial IP value: 0x%X\n", dos_header->e_ip);
	printf("\tInitial (relative) CS value: 0x%X\n", dos_header->e_cs);
	printf("\tFile address of relocation table: 0x%X\n", dos_header->e_lfarlc);
	printf("\tOverlay number: 0x%X\n", dos_header->e_ovno);
	printf("\tOEM identifier: 0x%X\n", dos_header->e_oemid);
	printf("\tOEM information: 0x%X\n", dos_header->e_oeminfo);
	printf("\tFile address of new exe header(e_lfanew): 0x%X\n\n", dos_header->e_lfanew);
}