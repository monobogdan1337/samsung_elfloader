/**
 * ELFLoader definition file
 * 
 * ©2026 Bogdan Nikolaev. All rights reserved.
 */
#ifndef ELF_LOADER_H
#define ELF_LOADER_H

#define ELF_LOADER_VERSION 100

#include <stddef.h>
#include <stdint.h>
#include <functionlib.h>
#include <hook.h>

/* Commands */
#define COMMAND_LOAD "ELF.Load"
#define COMMAND_UPDATE "ELF.Update"
#define COMMAND_KEYPRESS "ELF.KeyPress"
#define COMMAND_KEYRELEASE "ELF.KeyRelease"
#define COMMAND_UNLOAD "ELF.Unload"

/**
 * Fills platform-dependent structure with actual pointers to functions.
 * This should be implemented in ELFLoader/<Model name>/functions.c
 *
 * @param funcs Pointer to structure that receives actual function pointers
 */
void elAssignFunctions(FirmwareFuncs_t* funcs);

FirmwareFuncs_t* GetFirmwareFuncs();

/* ELFLoader funcs */

/**
 * Gets phone model.
 * 
 * @returns Phone model, which is defined in hook.h
 */
const char* GetPhoneModel();
/**
 * Gets ELFLoader version.
 * 
 * @returns Version integer.
 */
unsigned int GetVersion();

void* GetAPI(ELFLoaderAPI api);

typedef struct {
    void* codeSectionPointer;
    int32_t(*main)(ExeMessage_t* message, ELFLoaderFuncs_t* funcs);
} ExeContext_t;

void CreateBitmapFromGUIBitmap(GuiBitmap_t* bitmap, Bitmap_t* outputBitmap);
Bitmap_t* CreateBitmap(uint16_t width, uint16_t height, BitmapFormat format);
void DestroyBitmap(Bitmap_t* bitmap);
void DrawBitmap(Bitmap_t* destination, Bitmap_t* source, uint16_t x, uint16_t y);
void DrawLine(Bitmap_t* destination, float x1, float y1, float x2, float y2, Color_t color);
void DrawPixel(Bitmap_t* destination, uint16_t x, uint16_t y, Color_t color);
void DrawRect(Bitmap_t* destination, int16_t x, int16_t y, int16_t width, int16_t height, Color_t color);
void FillRect(Bitmap_t* destination, int16_t x, int16_t y, int16_t width, int16_t height, Color_t color);

#endif