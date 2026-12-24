#ifndef INFINEON_HOOK_H
#define INFINEON_HOOK_H

#define HOOK_VERSION L"Infineon ELFLoader v1.0 by monobogdan"

/* 
    This describes MMI messages to hooked window.

    Please note that by default, MMI only sends that keys, which has described somewhere in bitmask.
    We can't patch it for now.
*/
#define MMI_MESSAGE_CREATE 49
#define MMI_MESSAGE_CANCEL 40
#define MMI_MESSAGE_KEY1 49
#define MMI_MESSAGE_KEY2 50
#define MMI_MESSAGE_KEY3 51
#define MMI_MESSAGE_POUND 42
#define MMI_MESSAGE_HASH 35

#define MMI_OFFSET_CONTROL1 772
#define MMI_OFFSET_CONTROL2 776

#define ELF_LOADER_MESSAGE_CREATE 1
#define ELF_LOADER_MESSAGE_UPDATE 2
#define ELF_LOADER_MESSAGE_DESTROY 3

#define HOOK_STORAGE_MAGIC_NUMBER 0x12341337

typedef struct
{
    unsigned int MagicNumber;
    uint32_t(*ElfLoaderEntry)(uint32_t window, uint32_t message);
} HookStorage;

#endif