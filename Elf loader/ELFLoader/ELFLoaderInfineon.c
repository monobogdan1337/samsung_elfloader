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
void LoaderMain(uint32_t message)
{
   void(*mmi_MessageBoxString)(uint32_t id, wchar_t* str, wchar_t* str2) = 0x404ECCB4 | 1;

   mmi_MessageBoxString(7, L"Hello from ELF!", L"");
}