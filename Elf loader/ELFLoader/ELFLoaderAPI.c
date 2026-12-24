#include <loader.h>

const char* GetPhoneModel()
{
    return "Samsung";
}

unsigned int GetVersion()
{
    return ELF_LOADER_VERSION;
}

EELFLoaderPlatform GetPlatform()
{
    return ELF_PLATFORM;
}