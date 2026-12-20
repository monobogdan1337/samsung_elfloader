#ifndef INFINEON_HOOK_H
#define INFINEON_HOOK_H

#define HOOK_VERSION L"Infineon ELFLoader v1.0 by monobogdan"

#define MMI_MESSAGE_CREATE 49

#define HOOK_STORAGE_MAGIC_NUMBER 0x12341337

typedef struct
{
    unsigned int MagicNumber;
    void(*ElfLoaderEntry)(uint32_t message);
} HookStorage;

#endif