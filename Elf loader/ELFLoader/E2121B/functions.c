/**
 * This file fills FirmwareFuncs_t structure with actual function pointers.
 * 
 * To port it onto another phone, find required functions here, create new functions.c file and add it to Makefile
 */
#include <loader.h>

 void elAssignFunctions(FirmwareFuncs_t* funcs)
 {
    /* Core */
    funcs->malloc = 0x434480 | 1;
    funcs->free = 0x40D980 | 1;
    funcs->fopen = 0x3527C0 | 1;
    funcs->fread = 0x24BAF0 | 1;
    funcs->fwrite = 0x352870 | 1;
    funcs->fclose = 0x34B798 | 1;
    funcs->ftell = 0x230F34 | 1;
    funcs->fseek = 0x232F50 | 1;
    funcs->atpSendCommand = 0x196394 | 1;
    funcs->playKeyTone = 0x48ABEC | 1;
    funcs->drawChars = 0x34EFE8 | 1;

    /* Display */
    funcs->getBitmap = 0x357A38 | 1;

    /* Audio */
 }

 