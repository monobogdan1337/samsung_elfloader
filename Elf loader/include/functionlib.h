/*
    This file contains function library.

    To make function exporting possible, they are located in structure, which is passed to ELFs at initialization
*/

#define FUNCTION_LIB_DEFINED 1

typedef struct
{
    unsigned int Width;
    unsigned int Height;
    void* Memory;
    unsigned short* Buffer; /* 565 */
    unsigned int Stride;
    unsigned int AlphaChannel;
} GuiBitmap_t;

#define GETBITMAP_TYPE_MAIN 8

typedef struct
{
    void*(*malloc)(size_t sz);
    void*(*free)(void* ptr);

    void*(*fopen)(const char* fileName, const char* mode);
    size_t(*fread)(void* buf, size_t length, size_t count, void* fileHandle);
    size_t(*fwrite)(void* buf, size_t length, size_t count, void* fileHandle);
    int(*fflush)(void* fileHandle);
    void(*fclose)(void* fileHandle);

    GuiBitmap_t*(*getBitmap)(uint32_t type);
} FirmwareFuncs_t;