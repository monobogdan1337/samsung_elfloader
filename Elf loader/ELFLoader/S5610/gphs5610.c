#include "S5610_offsets.h"
#include "hook.h"

// Adjust with EL.bin size
#define ELF_LOADER_STATIC_SIZE 32768

/**
 * This is getSystemProp function hook, which allows us to execute native code from Java-side.
 * This hook accepts two commands:
 * <ul>
 *  <li>EA (which loads binary code from /c/bin/el.bin and stores pointer to it in hijacked variable)</li>
 *  <li>EU (which unloads binary code and releases resources)</li>
 * </ul>
 * 
 * All other commands (events) are redirected directly into loaded binary, which is ELFLoader.
 * Usage (in Java): System.getProperty("command")
 * 
 */
const char* getSystemProp(char* propertyName)
{
    char*(*findProp)(void* context, char* propertyName) = 0xE0172774 | 1; // Need to call original function

    /* Initialize function pointers (they will go in literal pool and therefore portable) */
    void*(*malloc)(unsigned int sz) = FUNC_MALLOC;
    void(*free)(void* ptr) = FUNC_FREE;

    void*(*fopen)(const char* fileName, const char* mode) = FUNC_FOPEN;
    unsigned int(*fread)(void* buf, unsigned int length, unsigned int count, void* fileHandle) = FUNC_FREAD;
    void(*fclose)(void* fileHandle) = FUNC_FCLOSE;

    HookStorage* storage = (HookStorage*)0x22B137A4; // Pointer to global state variable, which holds magic number and pointer to ELFLoader entry point

    // Command handler. All hook commands should start from 'E'
    if(propertyName[0] == 'E')
    {
        // Load command
        if(propertyName[1] == 'A')
        {
            void* handle = fopen("/c/bin/el.bin", "rb");

            if(!handle)
                return ELF_RESULT_UNABLE_TO_OPEN_LOADER;

            void* elfLoaderCode = malloc(ELF_LOADER_STATIC_SIZE);
            if(!elfLoaderCode)
            {
                fclose(handle);
                return ELF_RESULT_MALLOC_FAILED;
            }

            fread(elfLoaderCode, ELF_LOADER_STATIC_SIZE, 1, handle);
            fclose(handle);  
            
            storage->MagicNumber = HOOK_STORAGE_MAGIC_NUMBER;
            storage->ElfLoaderEntry =  (unsigned int)elfLoaderCode | 1;

            return ELF_RESULT_OK;
        }

        if(propertyName[1] == 'U')
        {
            if(storage->MagicNumber == HOOK_STORAGE_MAGIC_NUMBER)
            {
                free(storage->ElfLoaderEntry - 1);
                storage->MagicNumber = 0;
                storage->ElfLoaderEntry = 0; // Release all resources

                return ELF_RESULT_UNLOADED;
            }
        }
    }

    // Pass property (command) to ELFLoader
    if(storage->MagicNumber == HOOK_STORAGE_MAGIC_NUMBER)
    {
        return storage->ElfLoaderEntry((void*)storage->ElfLoaderEntry, propertyName);
    }
    
    unsigned int* appProps = 0x22F0E8EC;
    return findProp(*appProps, propertyName);
}