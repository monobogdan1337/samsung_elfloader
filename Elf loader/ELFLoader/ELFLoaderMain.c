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
#include <stdlib.h>

FirmwareFuncs_t fwFuncs = { 0 };
ELFLoaderFuncs_t elFuncs = { 0 };

ExeContext_t context = { 0 };

const char* ret = 0;

/**
 * Gets file size
 * 
 * @param fileHandle Handle of file openeded with fwFuncs.fopen
 */
long GetFileSize(void* fileHandle)
{
    fwFuncs.fseek(fileHandle, 0, 2);
    long length = fwFuncs.ftell(fileHandle);
    fwFuncs.fseek(fileHandle, 0, 0);

    return length;
}

/**
 * Sends message to current EXE file loaded.
 * 
 * @param message Message numeric identificator
 * @param parameter Optional parameter
 * 
 * @returns EXE result code or -1 on failure if context is not initialized
 */
int32_t SendMessage(Message_t message, uint32_t parameter)
{
    ExeMessage_t msg;
    msg.Message = message;
    msg.Parameter = parameter;

    if(context.main)
       return context.main(&msg, &elFuncs);

    return -1;
}

int ConvertArgumentToKeyCode(const char* arg)
{
    return atoi(arg);
}

/**
 * Implements ELF.Load command, which loads EXE file passed in arg parameter.
 * This function initializes ExeContext and fills it with pointer to .text section and main function.
 * After that, it sends Init message to allow program initialization.
 * 
 * @param arg Full path to EXE file
 * @returns EXEOpenFailed if file can't be openeded, EXEMallocFailed if allocation for file failed or EXEOK if everything is OK
 */
const char* EventLoad(const char* arg)
{
    FILE* f = fwFuncs.fopen(arg, "rb");

    if(!f)
        return "EXEOpenFailed";

    long fileSize = GetFileSize(f);
    context.codeSectionPointer = fwFuncs.malloc(fileSize);

    if(!context.codeSectionPointer)
        return "EXEMallocFailed";

    fwFuncs.fread(context.codeSectionPointer, 1, fileSize, f);
    context.main = (size_t)context.codeSectionPointer | 1;
    fwFuncs.fclose(f);

    SendMessage(EXE_MESSAGE_INIT, 0);

    return "EXEOK";
}

void EventUpdate()
{
    SendMessage(EXE_MESSAGE_UPDATE, 0);
}

void EventKeyPressed(const char* arg)
{
    SendMessage(EXE_MESSAGE_KEY_PRESS, ConvertArgumentToKeyCode(arg));
}

void EventKeyReleased(const char* arg)
{
    SendMessage(EXE_MESSAGE_KEY_RELEASE, ConvertArgumentToKeyCode(arg));
}

const char* EventUnload()
{
    SendMessage(EXE_MESSAGE_RELEASE, 0);
}

void* GetAPI(ELFLoaderAPI api)
{
    switch(api)
    {
        case APIOS:
            return &fwFuncs;
    }

    return 0;
}

FirmwareFuncs_t* GetFirmwareFuncs()
{
    return &fwFuncs;
}

void elAssignELFLoaderFunctions()
{
    elFuncs.GetPhoneModel = GetPhoneModel;
    elFuncs.GetVersion = GetVersion;
    elFuncs.GetAPI = GetAPI;
}

int kp = 0;

__attribute__((section(".elfentry"), used))
// Relativeaddr is supplied by getPropertyHook and denotes pointer to LoaderMain in heap
const char* LoaderMain(uint32_t relativeAddr, const char* eventStr)
{
    elAssignFunctions(&fwFuncs);
    elAssignELFLoaderFunctions();

    GuiBitmap_t* bitmap = fwFuncs.getBitmap(GETBITMAP_TYPE_MAIN);

    Bitmap_t bmp;
    CreateBitmapFromGUIBitmap(bitmap, &bmp);

    //short clip[4] = { 0, 0, 128, 160 };
    //fwFuncs.drawChars(0x0, clip, 0u, 0, 0, 0, 0, 0, 32, 20, L"Я очень люблю АвтоВАЗ и балдею", sizeof(L"Я очень люблю АвтоВАЗ и балдею от него"));

    /* Process commands */
    if(strcmp(eventStr, COMMAND_UPDATE) == 0)
    {
        EventUpdate();
    
        return "UOK";
    }

    if(strcmp(eventStr, COMMAND_UNLOAD) == 0)
    {
        EventUnload();

        return "UNOK";
    }

    if(strstr(eventStr, COMMAND_LOAD))
    {
        char* arg = strchr(eventStr, ' ') + 1;
        return ret =  EventLoad(arg);
    }

    if(strstr(eventStr, COMMAND_KEYPRESS))
    {
        
        char* arg = strchr(eventStr, ' ') + 1;
        EventKeyPressed(arg);

        kp = 1;

        return "POK";
    }

    if(eventStr, COMMAND_KEYRELEASE)
    {
        char* arg = strchr(eventStr, ' ') + 1;
        EventKeyReleased(arg);

        kp = 0;

        return "ROK";
    }

    

    return "ElfLoader2";
}