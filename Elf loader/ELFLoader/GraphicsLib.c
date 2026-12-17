#include <loader.h>

void CreateBitmapFromGUIBitmap(GuiBitmap_t* bitmap, Bitmap_t* outputBitmap)
{
    outputBitmap->Format = BitmapFormatRGB565;
    outputBitmap->Width = bitmap->Width;
    outputBitmap->Height = bitmap->Height;
    outputBitmap->Pixels = bitmap->Buffer;
}

Bitmap_t* CreateBitmap(uint16_t width, uint16_t height, BitmapFormat format)
{
    FirmwareFuncs_t* funcs = GetFirmwareFuncs();

    if(width < 1 || height < 1 || format == BitmapFormatUnknown)
        return 0;

    size_t sz = width * height * 2;
    Bitmap_t* ret = (Bitmap_t*)funcs->malloc(sizeof(Bitmap_t) + sz);
    if(!ret)
        return 0; /* Allocation failed */
    
    ret->Width = width;
    ret->Height = height;
    ret->Format = format;
    ret->Pixels = ret + 1;
    
    return ret;
}

void DestroyBitmap(Bitmap_t* bitmap)
{
    if(bitmap)
        GetFirmwareFuncs()->free(bitmap);
}

void PutPixel565(Bitmap_t* output, uint16_t x, uint16_t y, Color_t color)
{
    output->Pixels[y * output->Width + x] = color;
}

void DrawBitmap(Bitmap_t* destination, Bitmap_t* source, uint16_t x, uint16_t y)
{

}

void DrawLine(Bitmap_t* destination, float x1, float y1, float x2, float y2, Color_t color)
{
    float x, y, dx, dy, step;
    int i;
    
    dx = ((float)x2 - x1);
    dy = ((float)y2 - y1);

    if (abs(dx) >= abs(dy))
        step = abs(dx);
    else
        step = abs(dy);

    dx = dx / step;
    dy = dy / step;
    x = x1;
    y = y1;
    i = 0;

    while (i <= step) {
        
        PutPixel565(destination, (uint16_t)x, (uint16_t)y, color);
        x = x + dx;
        y = y + dy;
        i = i + 1;
    }
}

void DrawPixel(Bitmap_t* destination, uint16_t x, uint16_t y, Color_t color)
{
    PutPixel565(destination, x, y, color);
}

void DrawRect(Bitmap_t* destination, int16_t x, int16_t y, int16_t width, int16_t height, Color_t color)
{
    int16_t x2 = x + width;
    int16_t y2 = y + height;

    if(x < 0)
        x = 0;

    if(y < 0)
        y = 0;

    if(x2 >= destination->Width)
        x2 = destination->Width - 1;
    
    if(y2 >= destination->Height)
        y2 = destination->Height - 1;

    for(int i = y; i < y2; i++)
    {
        destination->Pixels[i * destination->Width + x] = color;
        destination->Pixels[i * destination->Width + x2] = color;
    }

    for(int i = x; i < x2; i++)
    {
        destination->Pixels[y * destination->Width + i] = color;
        destination->Pixels[y2 * destination->Width + i] = color;
    }
}

void FillRect(Bitmap_t* destination, int16_t x, int16_t y, int16_t width, int16_t height, Color_t color)
{
    int16_t x2 = x + width;
    int16_t y2 = y + height;

    if(x < 0)
        x = 0;

    if(y < 0)
        y = 0;

    if(x2 >= destination->Width)
        x2 = destination->Width - 1;
    
    if(y2 >= destination->Height)
        y2 = destination->Height - 1;

    for(int i = y; i < y2; i++)
    {
        for(int j = x; j < x2; j++)
            destination->Pixels[i * destination->Width + j] = color;
    }
}
