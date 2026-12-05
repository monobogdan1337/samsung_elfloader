#ifndef HOOK_H
#define HOOK_H

#ifdef MODEL_C3222
#define FUNC_STRCMP 0x9056D818 | 1
#define FUNC_SPRINTF 0x905687B4 | 1
#define FUNC_MALLOC 0x9076727C | 1 // We use Java heap allocatlr
#define FUNC_FREE 0x9076732C | 1
#define FUNC_FOPEN 0x90566880 | 1
#define FUNC_FREAD 0x90598460 | 1
#define FUNC_FCLOSE 0x9057E9FC | 1

// Address of global variable where we store pointer to ELFLoader
// Usually it's somewhere near ER_RAM_NOTZI_CB segment end (which is cacheable, but not zero initialized).
#define GLOBAL_VARIABLE 0xA8C27480

#define MODEL_DEFINED 1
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