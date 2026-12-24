/*
    This file contains function library.

    To make function exporting possible, they are located in structure, which is passed to ELFs at initialization
*/

#define FUNCTION_LIB_DEFINED 1

 /**
  * Represents MIDP bitmap. This structure is used directly by JVM.
  */
typedef struct
{
    unsigned int Width; /*!< Represents bitmap width. */
    unsigned int Height; /*!< Represents bitmap height. */
    void* Memory; /*!< Purpose of this is unknown. */
    unsigned short* Buffer; /*!< Pointer to actual bitmap data */
    unsigned int Stride; /*!< Stride of bitmap, i.e size in bytes of single scanline */
    unsigned int AlphaChannel; /*!< Alphachannel flag. Do not use it it. */
} GuiBitmap_t;

/**
 * This define is used to get primary GuiBitmap_t for midlet in FirmwareFuncs_t::getBitmap function.
 */
#define GETBITMAP_TYPE_MAIN 8

#define KEY_TONE_1 0x69
#define KEY_TONE_2 0x79
#define KEY_TONE_3 0x7A

/**
 * This structre contains actual pointers to firmware functions.
 * 
 * Please add new functions to end of this structure to not break existing ELF's
 */
typedef struct
{
    /* Allocator */
    void*(*malloc)(size_t sz);
    void*(*free)(void* ptr);

    /* Files */
    void*(*fopen)(const char* fileName, const char* mode);
    size_t(*fread)(void* buf, size_t length, size_t count, void* fileHandle);
    size_t(*fwrite)(void* buf, size_t length, size_t count, void* fileHandle);
    int(*fflush)(void* fileHandle);
    void(*fclose)(void* fileHandle);
    long(*ftell)(void* fileHandle);
    int(*fseek)(void* fileHandle, long offset, int origin);

    /* Screen */
    GuiBitmap_t*(*getBitmap)(uint32_t type);
    void(*drawChars)(int color, short* clip, void* dst, int dotted, int face, int style, int size, int x, int y, int anchor, wchar_t* text, int textLen);

    /* Phone */
    void(*atpSendCommand)(const char* string, uint16_t length);
    void(*playKeyTone)(uint16_t keyToneId);
} SwiftFirmwareFuncs_t;

typedef struct {
    uint16_t x;
    uint16_t y;
    uint16_t width;
    uint16_t height;
} ClipRect_t;

typedef struct
{
    /* Allocator */
    void*(*malloc)(size_t sz);
    void*(*free)(void* ptr);

    /* Files (IFS_*) */
    void*(*IFS_OpenFile)(const wchar_t* fileName, uint16_t mode);
    size_t(*IFS_ReadFile)(void* handle, void* buf, uint32_t length);
    size_t(*IFS_WriteFile)(void* handle, void* buf, uint32_t length);
    void(*IFS_CloseFile)(void* handle);
    uint32_t(*IFS_FTell)(void* fileHandle);
    int(*IFS_FSeek)(void* fileHandle, long offset, int origin);

    void(*MessageBox)(uint32_t id, wchar_t* str, wchar_t* str2);

    uint16_t*(*KidGetCurrentScreen)(uint32_t* ptr1, uint32_t* ptr2);
    void(*UHLCDUpdateScreen)(ClipRect_t* t);
    void(*KeyBeepOnce)(uint32_t id);

    uint16_t(*GetCurrentPressedKey)();

    uint32_t*(*GSMStartTimer)(uint32_t id, uint32_t ms, void(*callback)(), uint32_t userData);
    void(*GSMStopTimer)(uint32_t id);
} InfineonFirmwareFuncs_t;

/**
 * Enumeration with available API's to get. All API's are guaranteed to be present on any platform.
 */
typedef enum
{
    /**
     * Represents errorneous state, i.e when 0 was passed to GetAPI
     */
    APIUnknown = 0,
    /**
     * Used to get pointer to GraphicsLib_t structure
     */
    APIGraphics = 2,
    /**
     * Used to get Swift-specific functions
     */
    APISwift = 3,
    /**
     * Used to get Infineon-specific functions
     */
    APIInfineon = 4
} ELFLoaderAPI;

/**
 * This structure contains ELFLoader internal API, which is passed to ELF's and can be used to retrieve information and other API's.
 */
typedef struct
{
    /**
     * Gets ELFLoader version
     * 
     * @returns el.bin version
     */
    unsigned int(*GetVersion)();
    /**
     * Gets phone model
     * 
     * @return Phone model name (i.e GT-E2121B or GT-C3222)
     */
    const char*(*GetPhoneModel)();

    void*(*GetAPI)(ELFLoaderAPI api);

    EELFLoaderPlatform(*GetPlatform)();
} ELFLoaderFuncs_t;

typedef enum
{
    KeyUnknown = 0,
    KeyUp = -1,
    KeyLeft = -3,
    KeyRight = -4,
    KeyDown = -2,
    KeyRSoft = -7,
    KeyLSoft = -6,
    KeyOK = -5,
    Key0 = 48,
    Key1 = 49,
    Key2 = 50,
    Key3 = 51,
    Key4 = 52,
    Key5 = 53,
    Key6 = 54,
    Key7 = 55,
    Key8 = 56,
    Key9 = 57,
    KeyStar = 42,
    KeyPound = 35
} EKeyCode;

/**
 * Represents bitmap format.
 */
typedef enum 
{
    /**
     * Unknown bitmap format
     */
    BitmapFormatUnknown = 0,
    /**
     * RGB565 bitmap format. Pixel is described by 16-bit value.
     */
    BitmapFormatRGB565 = 1
} BitmapFormat;

/**
 * Represents GrapicsLib bitmap. See GraphicsLib_t for more info.
 */
typedef struct
{
    uint16_t Width; /*!< Width of bitmap in pixels. Can be up to 65536. */
    uint16_t Height; /*!< Height of bitmap in pixels. Can be up to 65536. */
    BitmapFormat Format; /*!< Represents bitmap format. See BitmapFormat enumeration for details */
    unsigned short* Pixels; /*!< Usually &Bitmap_t + sizeof(Bitmap_t) to prevent multiple allocations */
} Bitmap_t;

typedef unsigned short Color_t;

typedef struct
{
    void(*CreateBitmapFromGUIBitmap)(GuiBitmap_t* bitmap, Bitmap_t* outputBitmap);
    Bitmap_t*(*CreateBitmap)(uint16_t width, uint16_t height, BitmapFormat format);
    void(*DestroyBitmap)(Bitmap_t* bitmap);
    void(*DrawBitmap)(Bitmap_t* destination, Bitmap_t* source, uint16_t x, uint16_t y);
    void(*DrawLine)(Bitmap_t* destination, float x1, float y1, float x2, float y2, Color_t color);
    void(*DrawPixel)(Bitmap_t* destination, uint16_t x, uint16_t y, Color_t color);
    void(*DrawRect)(Bitmap_t* destination, uint16_t x, uint16_t y, uint16_t width, uint16_t height, Color_t color);
    void(*FillRect)(Bitmap_t* destination, uint16_t x, uint16_t y, uint16_t width, uint16_t height, Color_t color);
} GraphicsLib_t;

typedef enum
{
    EXE_MESSAGE_UNKNOWN = 0,
    EXE_MESSAGE_INIT,
    EXE_MESSAGE_UPDATE,
    EXE_MESSAGE_KEY_PRESS,
    EXE_MESSAGE_KEY_RELEASE,
    EXE_MESSAGE_RELEASE
} Message_t;

typedef struct
{
    Message_t Message;
    uint32_t Parameter;
} ExeMessage_t;