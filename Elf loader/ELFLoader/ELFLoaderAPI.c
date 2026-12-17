#include <loader.h>

const char* GetPhoneModel()
{
    return MODEL_NAME;
}

unsigned int GetVersion()
{
    return ELF_LOADER_VERSION;
}