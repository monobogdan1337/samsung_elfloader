/**
 * Test menu hook
 * 
 * This function hijacks window context from test menu on Samsung phones.
 * It can be used to execute arbitary code and implement ELFLoader
 * 
 */
#include "E2121B_offsets.h"
#include <stddef.h>
#include <stdint.h>
#include "hook_infineon.h"

/* Window struct offsets */
#define WIN_TITLE_OFFSET 226

/* File IO modes */
#define FILE_MODE_READ 1
#define FILE_MODE_WRITE 32786

// Adjust with EL.bin size
#define ELF_LOADER_STATIC_SIZE 32768

/**
 * This is 
 * 
 */
__attribute__((section(".hook"), used))
uint32_t mmi_Info_CB(void* window, int winId, int message, int unk)
{
    uint32_t winBase = (uint32_t)window;
    uint32_t(*IFS_OpenFile)(wchar_t* path, uint32_t mode) = 0x405F5E98 | 1;
    uint32_t(*IFS_CloseFile)(uint32_t handle) = 0x405F5FF0 | 1;
    uint32_t(*IFS_ReadFile)(uint32_t handle, void* pointer, uint32_t offset) = 0x40609BCC | 1;
    void(*mmi_MessageBoxString)(uint32_t id, wchar_t* str, wchar_t* str2) = 0x404ECCB4 | 1;
    void*(*malloc)(uint32_t sz) = 0x40210E28 | 1;

    void(*BuildMMIVersion)(void* a1, int a2) = 0x403F92D4 | 1;

    /*
         When porting to new model, please patch this address to any free 8-byte block in RAM. 
         You can get it either from Java JAR buffer, or WAP browser safely
    */
    HookStorage* storage = 0x60AC6D60;

    *((uint32_t*)(winBase + 676)) = 0xFFFF;
    *((uint32_t*)(winBase + 680)) = 0xFFFF;
    *((uint32_t*)(winBase + 684)) = 0xFFFF;
    *((uint32_t*)(winBase + MMI_OFFSET_CONTROL1)) = HOOK_VERSION; // This will print hook version

     /* It's very important to return valid values here. winBase + 0 seems like current window ID, while winBase +2 is somthing like window type or etc*/
    *((int16_t*)(winBase + 2)) = -3566;
    *((uint16_t*)winBase) = 576;

    if(message == 49)
    {
        // Open ELFLoader file
        uint32_t handle = IFS_OpenFile(L"M:/bin/el.bin", FILE_MODE_READ);

        if(!handle)
            mmi_MessageBoxString(7, L"Can't open ELFLoader", L"");
        else
        {
            // Read ELFLoader to memory
            void* elfLoader = malloc(ELF_LOADER_STATIC_SIZE);

            if(!elfLoader)
                mmi_MessageBoxString(7, L"malloc failed", L"");

            IFS_ReadFile(handle, elfLoader, ELF_LOADER_STATIC_SIZE);
            IFS_CloseFile(handle);

            // Store pointer to ELFLoader entry function and write magicn umber
            storage->ElfLoaderEntry = (uint32_t)elfLoader | 1;
            storage->MagicNumber = HOOK_STORAGE_MAGIC_NUMBER;
        }
    }

    /* Translate message to ELFLoader */
    if(storage->MagicNumber == HOOK_STORAGE_MAGIC_NUMBER)
         return storage->ElfLoaderEntry(winBase, message);
    else
        mmi_MessageBoxString(7, L"Hook storage mismatch", L""); // This means HookStorage was overwritten in RAM, and therefore, pointer to it should be moved elsewhere

    //malloc(128);

    return 0;
}