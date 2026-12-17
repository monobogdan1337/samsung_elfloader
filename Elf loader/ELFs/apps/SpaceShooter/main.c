#include <stdint.h>
#include <stddef.h>
#include <functionlib.h>

ELFLoaderFuncs_t* elfLoaderFuncs = 0;
FirmwareFuncs_t* fwFuncs = 0;

void ExeInit()
{
    
}

void ExeFree()
{

}

void ExeUpdate()
{

}

void ExeKeyPress(uint32_t keyCode)
{

}

void ExeKeyRelease(uint32_t keyRelease)
{

}

/**
 * Application entry point.
 * 
 * ELFLoader passes here events
 */
__attribute__((section(".elfentry"), used))
int32_t main(ExeMessage_t* message, ELFLoaderFuncs_t* funcs)
{
    elfLoaderFuncs = funcs;

    switch(message->Message)
    {
        case EXE_MESSAGE_INIT:
            ExeInit();
            break;
        case EXE_MESSAGE_UPDATE:
            ExeUpdate();
            break;
        case EXE_MESSAGE_RELEASE:
            ExeFree();
            break;
        case EXE_MESSAGE_KEY_PRESS:
            ExeKeyPress(message->Parameter);
            break;
        case EXE_MESSAGE_KEY_RELEASE:
            ExeKeyRelease(message->Parameter);
            break;
    }
    
    return 1;
}