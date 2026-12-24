/* Dummy file to port ELFLoader on another phones. Copy it to <model name>/functions.c */

/**
 * This file fills FirmwareFuncs_t structure with actual function pointers.
 * 
 * To port it onto another phone, find required functions here, create new functions.c file and add it to Makefile
 */
#include <loader.h>

 void elAssignFunctions(FirmwareFuncs_t* funcs)
 {
    /* Core */
    funcs->malloc = 0 | 1;
    funcs->free = 0 | 1;
    funcs->fopen = 0 | 1;
    funcs->fread = 0 | 1;
    funcs->fwrite = 0 | 1;
    funcs->fclose = 0 | 1;
    funcs->ftell = 0 | 1;
    funcs->fseek = 0 | 1;
    funcs->atpSendCommand = 0 | 1;
    funcs->playKeyTone = 0 | 1;
    funcs->drawChars = 0 | 1;

    /* Display */
    funcs->getBitmap = 0 | 1;

    /* Audio */
 }

 