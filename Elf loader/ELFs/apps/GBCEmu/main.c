#define ENABLE_LCD 1

#include <stdint.h>
#include <stddef.h>
#include <functionlib.h>
#include "peanut_gb.h"

ELFLoaderFuncs_t* elfLoaderFuncs = 0;
FirmwareFuncs_t* fwFuncs = 0;

struct gb_s emuContext = { 0 };

uint8_t rom[32768] = { 0 };
uint8_t* ram = 0;

GuiBitmap_t* bmp = 0;
uint32_t inited = 0;

uint8_t gb_rom_read(struct gb_s *gb, const uint_fast32_t addr)
{
    return rom[addr];
}

uint8_t gb_cart_ram_read(struct gb_s *gb, const uint_fast32_t addr)
{
    return ram[addr];
}

void gb_cart_ram_write(struct gb_s *gb, const uint_fast32_t addr,
		       const uint8_t val)
{
    ram[addr] = val;
}

void gb_error(struct gb_s *gb, const enum gb_error_e gb_err, const uint16_t val)
{
    const char* errStr = "None";

    /*GB_UNKNOWN_ERROR,
    GB_INVALID_OPCODE,
    GB_INVALID_READ,
    GB_INVALID_WRITE,

    GB_INVALID_MAX*/
    switch(gb_err)
    {
        case GB_UNKNOWN_ERROR:
            errStr = "Unknown";
            break;
        case GB_INVALID_OPCODE:
            errStr = "Invalid opcode";
            break;
        case GB_INVALID_READ:
            errStr = "Invalid read";
            break;
        case GB_INVALID_WRITE:
            errStr = "Invalid write";
            break;
    }

    void* f = fwFuncs->fopen("/c/gbe.txt", "w");
    fwFuncs->fwrite(errStr, strlen(errStr), 1, f);
    fwFuncs->fclose(f);
}

/**
 * Draws scanline into framebuffer.
 */
void lcd_draw_line(struct gb_s *gb, const uint8_t pixels[160],
		   const uint_least8_t line)
{
    uint32_t palette[] = { 0xFFFFFF, 0xA5A5A5, 0x525252, 0x000000 };

    for(int i = 0; i < LCD_WIDTH; i++)
    {
        bmp->Buffer[line * bmp->Width + i] = palette[pixels[i] & 3];
    }
}

void ExeInit()
{
    fwFuncs = elfLoaderFuncs->GetAPI(APIOS);

    bmp = fwFuncs->getBitmap(GETBITMAP_TYPE_MAIN);

    void* f = fwFuncs->fopen("/c/mario.gb", "rb");
    size_t sz = fwFuncs->fread(rom, 1, 32768, f);
    fwFuncs->fclose(f);
    
    if(sz != 32768)
    {
        f = fwFuncs->fopen("/c/inite.txt", "w");
    //fwFuncs->fwrite(errStr, strlen(errStr), 1, f);
    fwFuncs->fclose(f);
    }

    enum gb_init_error_e e = gb_init(&emuContext, gb_rom_read, gb_cart_ram_read, gb_cart_ram_write, gb_error, 0);
    gb_init_lcd(&emuContext, lcd_draw_line);

    ram = fwFuncs->malloc(0x20000);
    
    const char* errStr = "None";

    /*GB_UNKNOWN_ERROR,
    GB_INVALID_OPCODE,
    GB_INVALID_READ,
    GB_INVALID_WRITE,

    GB_INVALID_MAX*/
    /*switch(e)
    {
        case GB_INIT_INVALID_CHECKSUM:
            errStr = "Checksum error";
            break;
            case GB_INIT_CARTRIDGE_UNSUPPORTED:
            errStr = "Cartridge unsupported";
            break;
            case GB_INIT_NO_ERROR:
            errStr = "No error";
    }

    f = fwFuncs->fopen("/c/init.txt", "w");
    fwFuncs->fwrite(errStr, strlen(errStr), 1, f);
    fwFuncs->fclose(f);
*/
    inited = 1;
}

void ExeFree()
{
    //fwFuncs->free(rom);
    //fwFuncs->free(ram);
}

void ExeUpdate()
{
    if(inited)
        gb_run_frame(&emuContext);
}

void emuSetJoypadBits(EKeyCode keyCode, uint8_t state) {
    switch(keyCode)
    {
        case KeyLeft:
            emuContext.direct.joypad_bits.left = state ? 1 : 0;
            break;
        case KeyRight:
            emuContext.direct.joypad_bits.right = state ? 1 : 0;
            break;
        case KeyOK:
            emuContext.direct.joypad_bits.start = state ? 1 : 0;
            break;
        case KeyLSoft:
            emuContext.direct.joypad_bits.a = state ? 1 : 0;
            break;
        case KeyRSoft:
            emuContext.direct.joypad_bits.b = state ? 1 : 0;
            break;
        case KeyDown:
            emuContext.direct.joypad_bits.down = state ? 1 : 0;
            break;
        case KeyUp:
            emuContext.direct.joypad_bits.up = state ? 1 : 0;
    }
}

void ExeKeyPress(EKeyCode keyCode)
{
    emuSetJoypadBits(keyCode, 1);
}

void ExeKeyRelease(EKeyCode keyCode)
{
    emuSetJoypadBits(keyCode, 0);
}

/**
 * Application entry point.
 * 
 * ELFLoader passes here events
 */
__attribute__((section(".elfentry"), used))
int32_t main(ExeMessage_t* message, ELFLoaderFuncs_t* funcs)
{
    elfLoaderFuncs = funcs;

    switch(message->Message)
    {
        case EXE_MESSAGE_INIT:
            ExeInit();
            break;
        case EXE_MESSAGE_UPDATE:
            ExeUpdate();
            break;
        case EXE_MESSAGE_RELEASE:
            ExeFree();
            break;
        case EXE_MESSAGE_KEY_PRESS:
            ExeKeyPress((EKeyCode)message->Parameter);
            break;
        case EXE_MESSAGE_KEY_RELEASE:
            ExeKeyRelease((EKeyCode)message->Parameter);
            break;
    }
    
    return 1;
}