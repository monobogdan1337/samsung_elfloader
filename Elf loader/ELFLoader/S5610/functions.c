/**
 * This file fills FirmwareFuncs_t structure with actual function pointers.
 * 
 * To port it onto another phone, find required functions here, create new functions.c file and add it to Makefile
 */
#include <loader.h>

 void elAssignSwiftFunctions(SwiftFirmwareFuncs_t* funcs)
 {
    /* Core */
    funcs->malloc = 0xE0042020 | 1;
    funcs->free = 0xE003CD28 | 1;
    funcs->fopen = 0xE003CBD0 | 1;
    funcs->fread = 0xE003CC80 | 1;
    funcs->fwrite = 0xE003CE6C | 1;
    funcs->fclose = 0xE003C97C | 1;
    funcs->ftell = 0xE003CDE0 | 1;
    funcs->fseek = 0xE003CD30 | 1;
    funcs->atpSendCommand = 0x196394 | 1;
    funcs->playKeyTone = 0x48ABEC | 1;
    funcs->drawChars = 0x34EFE8 | 1;

    /* Display */
    funcs->getBitmap = 0xE0177028 | 1;

    /* Audio */
 }

 