/**
 * ELFLoader definition file
 * 
 * ©2026 Bogdan Nikolaev. All rights reserved.
 */
#ifndef ELF_LOADER_H
#define ELF_LOADER_H

#define ELF_LOADER_VERSION 100

typedef enum
{
    elpSwift = 1,
    elpInfineon = 2
} EELFLoaderPlatform;

#ifdef INFINEON
#define ELF_PLATFORM elpInfineon
#endif

#ifdef SWIFT
#define ELF_PLATFORM elpSwift
#endif

#ifndef ELF_PLATFORM
#error ELF_PLATFORM is undefined
#endif

#include <stddef.h>
#include <stdint.h>
#include <functionlib.h>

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
void elAssignSwiftFunctions(SwiftFirmwareFuncs_t* funcs);
/**
 * Fills platform-dependent structure with actual pointers to functions.
 * This should be implemented in ELFLoader/<Model name>/functions.c
 * 
 * @param funcs Pointer to structure that receives actual function pointers
 */
void elAssignInfineonFunctions(InfineonFirmwareFuncs_t* funcs);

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
/**
 * Gets current platform, where ELFLoader is running
 */
EELFLoaderPlatform GetPlatform();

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

/**
 * Loads EXE file from file system and stores it's pointer in ExeContext_t.
 * This function sends INIT message to exe file after loading.
 * 
 * @param fileName Absolute path to .exe file.
 * @returns ExeContext_t struct. Use ExeSendMessage to send messages to it.
 */
ExeContext_t EXELoad(const char* fileName);
/**
 * Unloads EXE file from memory and frees it's memory.
 * This function sends FREE message to exe file before freeing.
 * 
 * @param context Existing context
 */
void EXEUnload(ExeContext_t* context);
/**
 * Sends message to loaded EXE file.
 * 
 * @param message One of message described in Message_t structure
 * @param parameter Optional parameter. Can be pointer to struct.
 * @returns Result code from EXE message handler.
 */
int32_t EXESendMessage(ExeContext_t* context, Message_t message, uint32_t parameter);

#endif