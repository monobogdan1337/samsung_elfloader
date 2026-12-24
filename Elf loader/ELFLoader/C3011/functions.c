/**
 * This file fills FirmwareFuncs_t structure with actual function pointers.
 * 
 * To port it onto another phone, find required functions here, create new functions.c file and add it to Makefile
 */
#include <loader.h>

uint16_t GetCurrentPressedKey()
{
   /* Pressed_KeyCode variable. You can find it in UHSetPressedKey, in UHCallback function*/
   uint16_t* keyPressedPtr = 0x60495B80;
   
   return *keyPressedPtr;
}

void elAssignInfineonFunctions(InfineonFirmwareFuncs_t* funcs)
{
   /* Core */
   funcs->malloc = 0x40210E28 | 1;
   funcs->free = 0x4036E3E8 | 1;
   
   funcs->IFS_OpenFile = 0x405F5E98 | 1;
   funcs->IFS_ReadFile = 0x40609BCC | 1;
   funcs->IFS_WriteFile = 0x405F9340 | 1;
   funcs->IFS_CloseFile = 0x405F5FF0 | 1;
   funcs->IFS_FTell = 0x4066F81C | 1;
   funcs->IFS_FSeek = 0x405FF0A4 | 1;
   
   funcs->GetCurrentPressedKey = GetCurrentPressedKey;
   funcs->MessageBox = 0x404ECCB4 | 1;
   funcs->KidGetCurrentScreen = 0x4056C450 | 1;
   funcs->UHLCDUpdateScreen = 0x40671750 | 1;
   funcs->KeyBeepOnce = 0x40620E5C | 1;

   funcs->GSMStartTimer = 0x407E1770 | 1;
   funcs->GSMStopTimer = 0x406364A0 | 1;
}

 