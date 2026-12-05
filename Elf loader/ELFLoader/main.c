/**
 * ELFLoader main entry point
 * 
 * Please note that it's PIE binary, but it doesn't contain GOT.
 * The compiler generates GOT only when extern symbols are requested, or global variable is put into bss segment (i.e not initialized). So don't use them at all and pass everything by reference.
 */
#include <loader.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>

FirmwareFuncs_t funcs = { 0 };
void* logFile = 0;

const char* EventLoad(const char* eventStr)
{
    GuiBitmap_t* bitmap = funcs.getBitmap(GETBITMAP_TYPE_MAIN);

    for(int i = 0; i < 176 * 220; i++)
        bitmap->Buffer[i] = 0xFFFF;

    
}

void EventUpdate(const char* eventStr)
{
    GuiBitmap_t* bitmap = funcs.getBitmap(GETBITMAP_TYPE_MAIN);

    for(int i = 0; i < 176 * 220; i++)
        bitmap->Buffer[i] = 0xFE;
}

void EventKeyPressed(const char* eventStr)
{

}

void EventKeyReleased(const char* eventStr)
{

}

const char* EventUnload(const char* eventStr)
{

}

__attribute__((section(".elfentry"), used))
// Relativeaddr is supplied by getPropertyHook and denotes pointer to LoaderMain in heap
const char* LoaderMain(uint32_t relativeAddr, const char* eventStr)
{
    relativeAddr -= 1;
    void* buf;

    /* Check if function table is initialized, and if it's not - initialize it */
    if(funcs.fopen == 0)
        elAssignFunctions(&funcs);
    
    /* Handle commands */
    if(strstr(eventStr, COMMAND_LOAD))
        return EventLoad(eventStr);
    
    if(strcmp(eventStr, ELF_COMMAND_UNLOAD))
        return EventUnload(eventStr);

    
    


    return "ElfLoader";
}