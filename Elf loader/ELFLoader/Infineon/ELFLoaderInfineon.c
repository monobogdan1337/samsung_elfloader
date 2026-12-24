/**
 * ELFLoader main entry point for Infineon platform.
 * 
 * Please note that it's PIE binary, but it doesn't contain GOT.
 * The compiler generates GOT only when extern symbols are requested, or global variable is put into bss segment (i.e not initialized). So don't use them at all and pass everything by reference.
 */
#include <loader.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>

#include "elfloader_infineon.h"

InfineonFirmwareFuncs_t fwFuncs = { 0 };
ELFLoaderFuncs_t elFuncs = { 0 };

ExeContext_t context = { 0 };

void* GetAPI(ELFLoaderAPI api)
{
    return 0;
}

InfineonFirmwareFuncs_t* GetFirmwareFuncs()
{
    return &fwFuncs;
}

void elAssignELFLoaderFunctions(ELFLoaderFuncs_t* funcs)
{
    funcs->GetPhoneModel = GetPhoneModel;
    funcs->GetVersion = GetVersion;
    funcs->GetAPI = GetAPI;
    funcs->GetPlatform = GetPlatform;
}

void LoaderUpdate(uint32_t arg)
{
    if(fwFuncs.GetCurrentPressedKey() == KEY_UP)
        fwFuncs.MessageBox(7, L"Key", L"");

    fwFuncs.GSMStopTimer(TIMER_ID);
    fwFuncs.GSMStartTimer(TIMER_ID, 1000 / 60, LoaderUpdate, 0);
}

__attribute__((section(".elfentry"), used))
uint32_t LoaderMain(uint32_t window, uint32_t message)
{
    elAssignInfineonFunctions(&fwFuncs);
    elAssignELFLoaderFunctions(&elFuncs);

    uint32_t(*CreateMenu)(uint32_t id) = 0x4048B610 | 1;
    void(*AddMenu)(uint32_t menuId, wchar_t* str, uint32_t flags) = 0x4048B6B4 | 1;
    uint32_t(*ker_get_menu)(uint32_t textId) = 0x40548482 | 1;
    void(*ker_ExitReq)(uint32_t unk1, uint32_t unk2) = 0x403FEF40 | 1;
    void(*ker_DeleteReq)(uint32_t unk) = 0x405F31B4 | 1;

    
    void(*NVM_Write)(uint32_t fieldId, uint32_t len, void* ptr);
    void(*NVM_Read)(uint32_t fieldId, uint32_t len, void* ptr);

    /*uint32_t menu = CreateMenu(0xA);
    AddMenu(menu, ker_get_menu(2799), 0);
    AddMenu(menu, L"Test2", 0);

    *((uint32_t*)(window + 772)) = menu;*/

    if(message == 49)
    {
        //fwFuncs.GSMStartTimer(TIMER_ID, 1000 / 60, LoaderUpdate, 0);

        return 49168;
    }

    if(message == 40)
    {
        ker_ExitReq(61970, 0);
        *((uint16_t*)window) = 49168;
    }

    return 0;
}