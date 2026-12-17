#ifndef HOOK_H
#define HOOK_H

#ifdef MODEL_C3222
#include "C3222_offsets.h"

#define MODEL_NAME "GT-C3222"
#endif

#ifdef MODEL_E2121B
#include <E2121B_offsets.h>

#define MODEL_NAME "GT-E2121B"
#endif

#ifndef MODEL_DEFINED
#error Model is not defined. Please specify model using -DMODEL
#endif

#define HOOK_STORAGE_MAGIC_NUMBER 0x12341337

typedef struct
{
    unsigned int MagicNumber;
    char*(*ElfLoaderEntry)(void* elfBaseAddress, const char* propertyName);
} HookStorage;

#define ELF_RESULT_OK "EOK"
#define ELF_RESULT_UNABLE_TO_OPEN_LOADER "EUTOL"
#define ELF_RESULT_MALLOC_FAILED "EMF"
#define ELF_RESULT_READ_FAILED "ERF"
#define ELF_RESULT_UNLOADED "EUN"

#define ELF_LOADER_PATH "/c/bin/el.bin"

#define ELF_COMMAND_LOAD "EL"
#define ELF_COMMAND_UPDATE "EUP"
#define ELF_COMMAND_UNLOAD "EU"

/* From
 width           DCD ?
00000004 height          DCD ?                   ; XREF: LCDUIdrawRGB+32/w
00000008 mem             DCD ?                   ; offset
0000000C buffer          DCD ?                   ; offset
00000010 stride          DCD ?
00000014 alpha           DCD ?                   ; offset
*/

#endif