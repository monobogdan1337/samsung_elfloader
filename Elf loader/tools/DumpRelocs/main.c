#include <stdio.h>
#include <stdlib.h>

#include "elf.h"

int main(int argc, char** argv)
{
	Elf32_Ehdr hdr;

	if (argc < 3)
	{
		puts("Usage: DumpRelocs <Input file> <Output file>");
		return -1;
	}

	FILE* f = fopen(argv[1], "rb");
	FILE* output = fopen(argv[2], "ab");
	if (!f)
	{
		puts("Failed to open input file");
		return -1;
	}
	if (!output)
	{
		puts("Failed to open output file");
		return -1;
	}

	fread(&hdr, sizeof(hdr), 1, f);
	printf("Input file machine: %d, type: %d\n", hdr.e_type, hdr.e_machine);

	if (hdr.e_type != ET_EXEC)
	{
		puts("Expected ET_EXEC");
		return -1;
	}

	if (hdr.e_machine != EM_ARM)
	{
		puts("Expected EM_ARM");
		return -1;
	}

	if (hdr.e_ehsize != sizeof(hdr))
	{
		puts("Elf32_Ehdr size mismatch");
		return -1;
	}

	fseek(f, hdr.e_shoff, SEEK_SET);

	int numRelocs = 0;

	uint8_t sectionFound = 0;
	for (int i = 0; i < hdr.e_shnum; i++)
	{
		Elf32_Shdr shdr;

		fread(&shdr, sizeof(shdr), 1, f);
		if (shdr.sh_type == SHT_RELA)
			puts("Unsupported relocation type RELA");

		if (shdr.sh_type == SHT_REL)
		{
			sectionFound = 1;
			puts("Found SHT_REL section");

			fseek(f, shdr.sh_offset, SEEK_SET);
			// First pass: calculate relocation count
			for (int j = 0; j < shdr.sh_size / sizeof(Elf32_Rel); j++)
			{
				Elf32_Rel reloc;

				fread(&reloc, sizeof(reloc), 1, f);
				if(ELF32_R_TYPE(reloc.r_info) == R_ARM_ABS32)
					numRelocs++;
			}

			fseek(f, shdr.sh_offset, SEEK_SET);
			fwrite(&numRelocs, sizeof(numRelocs), 1, output);
			// Second pass: write relocations to file
			for (int j = 0; j < shdr.sh_size / sizeof(Elf32_Rel); j++)
			{
				Elf32_Rel reloc;

				fread(&reloc, sizeof(reloc), 1, f);
				if (ELF32_R_TYPE(reloc.r_info) != R_ARM_ABS32)
				{
					printf("Not exporting relocation of type %d\n", ELF32_R_TYPE(reloc.r_info));
				}
				else
				{
					// Write relocation address
					fwrite(&reloc.r_offset, sizeof(reloc.r_offset), 1, output);
				}
			}

			break;
		}
	}


	if (!sectionFound)
		puts("SHT_REL not found. Please check input file.");
	else
		printf("Successfuly exported %d relocations\n", numRelocs);

	return 0;
}