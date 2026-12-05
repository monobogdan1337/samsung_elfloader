/**
 * This file fills FirmwareFuncs_t structure with actual function pointers.
 * 
 * To port it onto another phone, find required functions here, create new functions.c file and add it to Makefile
 */
#include <loader.h>

 void elAssignFunctions(FirmwareFuncs_t* funcs)
 {
    /* Core */
    funcs->malloc = 0x9076727C | 1;
    funcs->free = 0x9076732C | 1;
    funcs->fopen = 0x90566880 | 1;
    funcs->fread = 0x90598460 | 1;
    funcs->fwrite = 0x9057E954 | 1;
    funcs->fclose = 0x9057E9FC | 1;

    /* Display */
    funcs->getBitmap = 0x9059732C | 1;

    /* Audio */
 }

 