#include "st7735_soft.h"
#define ST7735_X_OFFSET  2
#define ST7735_Y_OFFSET  1
#define GPIO_SET(port, pin)   ((port)->BSRR = (uint32_t)(pin))
#define GPIO_CLR(port, pin)   ((port)->BSRR = (uint32_t)(pin) << 16U)

#define LCD_SCL_HIGH()  GPIO_SET(LCD_SCL_GPIO_Port, LCD_SCL_Pin)
#define LCD_SCL_LOW()   GPIO_CLR(LCD_SCL_GPIO_Port, LCD_SCL_Pin)

#define LCD_SDA_HIGH()  GPIO_SET(LCD_SDA_GPIO_Port, LCD_SDA_Pin)
#define LCD_SDA_LOW()   GPIO_CLR(LCD_SDA_GPIO_Port, LCD_SDA_Pin)

#define LCD_CS_HIGH()   GPIO_SET(LCD_CS_GPIO_Port, LCD_CS_Pin)
#define LCD_CS_LOW()    GPIO_CLR(LCD_CS_GPIO_Port, LCD_CS_Pin)

#define LCD_DC_HIGH()   GPIO_SET(LCD_DC_GPIO_Port, LCD_DC_Pin)
#define LCD_DC_LOW()    GPIO_CLR(LCD_DC_GPIO_Port, LCD_DC_Pin)

#define LCD_RES_HIGH()  GPIO_SET(LCD_RES_GPIO_Port, LCD_RES_Pin)
#define LCD_RES_LOW()   GPIO_CLR(LCD_RES_GPIO_Port, LCD_RES_Pin)

static const uint8_t Font5x7[][5] = {
    {0x00,0x00,0x00,0x00,0x00}, // space
    {0x00,0x00,0x5F,0x00,0x00}, // !
    {0x00,0x07,0x00,0x07,0x00}, // "
    {0x14,0x7F,0x14,0x7F,0x14}, // #
    {0x24,0x2A,0x7F,0x2A,0x12}, // $
    {0x23,0x13,0x08,0x64,0x62}, // %
    {0x36,0x49,0x55,0x22,0x50}, // &
    {0x00,0x05,0x03,0x00,0x00}, // '
    {0x00,0x1C,0x22,0x41,0x00}, // (
    {0x00,0x41,0x22,0x1C,0x00}, // )
    {0x14,0x08,0x3E,0x08,0x14}, // *
    {0x08,0x08,0x3E,0x08,0x08}, // +
    {0x00,0x50,0x30,0x00,0x00}, // ,
    {0x08,0x08,0x08,0x08,0x08}, // -
    {0x00,0x60,0x60,0x00,0x00}, // .
    {0x20,0x10,0x08,0x04,0x02}, // /
    {0x3E,0x51,0x49,0x45,0x3E}, // 0
    {0x00,0x42,0x7F,0x40,0x00}, // 1
    {0x42,0x61,0x51,0x49,0x46}, // 2
    {0x21,0x41,0x45,0x4B,0x31}, // 3
    {0x18,0x14,0x12,0x7F,0x10}, // 4
    {0x27,0x45,0x45,0x45,0x39}, // 5
    {0x3C,0x4A,0x49,0x49,0x30}, // 6
    {0x01,0x71,0x09,0x05,0x03}, // 7
    {0x36,0x49,0x49,0x49,0x36}, // 8
    {0x06,0x49,0x49,0x29,0x1E}, // 9
    {0x00,0x36,0x36,0x00,0x00}, // :
    {0x00,0x56,0x36,0x00,0x00}, // ;
    {0x08,0x14,0x22,0x41,0x00}, // <
    {0x14,0x14,0x14,0x14,0x14}, // =
    {0x00,0x41,0x22,0x14,0x08}, // >
    {0x02,0x01,0x51,0x09,0x06}, // ?
    {0x32,0x49,0x79,0x41,0x3E}, // @
    {0x7E,0x11,0x11,0x11,0x7E}, // A
    {0x7F,0x49,0x49,0x49,0x36}, // B
    {0x3E,0x41,0x41,0x41,0x22}, // C
    {0x7F,0x41,0x41,0x22,0x1C}, // D
    {0x7F,0x49,0x49,0x49,0x41}, // E
    {0x7F,0x09,0x09,0x09,0x01}, // F
    {0x3E,0x41,0x49,0x49,0x7A}, // G
    {0x7F,0x08,0x08,0x08,0x7F}, // H
    {0x00,0x41,0x7F,0x41,0x00}, // I
    {0x20,0x40,0x41,0x3F,0x01}, // J
    {0x7F,0x08,0x14,0x22,0x41}, // K
    {0x7F,0x40,0x40,0x40,0x40}, // L
    {0x7F,0x02,0x0C,0x02,0x7F}, // M
    {0x7F,0x04,0x08,0x10,0x7F}, // N
    {0x3E,0x41,0x41,0x41,0x3E}, // O
    {0x7F,0x09,0x09,0x09,0x06}, // P
    {0x3E,0x41,0x51,0x21,0x5E}, // Q
    {0x7F,0x09,0x19,0x29,0x46}, // R
    {0x46,0x49,0x49,0x49,0x31}, // S
    {0x01,0x01,0x7F,0x01,0x01}, // T
    {0x3F,0x40,0x40,0x40,0x3F}, // U
    {0x1F,0x20,0x40,0x20,0x1F}, // V
    {0x7F,0x20,0x18,0x20,0x7F}, // W
    {0x63,0x14,0x08,0x14,0x63}, // X
    {0x07,0x08,0x70,0x08,0x07}, // Y
    {0x61,0x51,0x49,0x45,0x43}, // Z
};

static void LCD_DelayShort(void)
{
    __NOP();
}

static void LCD_WriteByte(uint8_t data)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        LCD_SCL_LOW();

        if (data & 0x80)
        {
            LCD_SDA_HIGH();
        }
        else
        {
            LCD_SDA_LOW();
        }

        LCD_DelayShort();
        LCD_SCL_HIGH();
        LCD_DelayShort();

        data <<= 1;
    }
}

static void LCD_WriteCommand(uint8_t cmd)
{
    LCD_CS_LOW();
    LCD_DC_LOW();
    LCD_WriteByte(cmd);
    LCD_CS_HIGH();
}

static void LCD_WriteData8(uint8_t data)
{
    LCD_CS_LOW();
    LCD_DC_HIGH();
    LCD_WriteByte(data);
    LCD_CS_HIGH();
}

static void LCD_WriteData16(uint16_t data)
{
    LCD_CS_LOW();
    LCD_DC_HIGH();
    LCD_WriteByte(data >> 8);
    LCD_WriteByte(data & 0xFF);
    LCD_CS_HIGH();
}

static void ST7735_SetAddressWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    x0 += ST7735_X_OFFSET;
    x1 += ST7735_X_OFFSET;
    y0 += ST7735_Y_OFFSET;
    y1 += ST7735_Y_OFFSET;

    LCD_WriteCommand(0x2A);
    LCD_WriteData8(0x00);
    LCD_WriteData8(x0);
    LCD_WriteData8(0x00);
    LCD_WriteData8(x1);

    LCD_WriteCommand(0x2B);
    LCD_WriteData8(0x00);
    LCD_WriteData8(y0);
    LCD_WriteData8(0x00);
    LCD_WriteData8(y1);

    LCD_WriteCommand(0x2C);
}

void ST7735_Init(void)
{
    LCD_CS_HIGH();
    LCD_SCL_HIGH();
    LCD_SDA_HIGH();

    LCD_RES_LOW();
    HAL_Delay(50);
    LCD_RES_HIGH();
    HAL_Delay(120);

    LCD_WriteCommand(0x01);
    HAL_Delay(150);

    LCD_WriteCommand(0x11);
    HAL_Delay(120);

    LCD_WriteCommand(0x3A);
    LCD_WriteData8(0x05);

    LCD_WriteCommand(0x36);
    LCD_WriteData8(0x00);

    LCD_WriteCommand(0x29);
    HAL_Delay(50);

    ST7735_FillScreen(COLOR_BLACK);
}

void ST7735_DrawPixel(uint16_t x, uint16_t y, uint16_t color)
{
    if (x >= ST7735_WIDTH || y >= ST7735_HEIGHT)
    {
        return;
    }

    ST7735_SetAddressWindow(x, y, x, y);
    LCD_WriteData16(color);
}

void ST7735_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    if (x >= ST7735_WIDTH || y >= ST7735_HEIGHT)
    {
        return;
    }

    if (x + w > ST7735_WIDTH)
    {
        w = ST7735_WIDTH - x;
    }

    if (y + h > ST7735_HEIGHT)
    {
        h = ST7735_HEIGHT - y;
    }

    ST7735_SetAddressWindow(x, y, x + w - 1, y + h - 1);

    LCD_CS_LOW();
    LCD_DC_HIGH();

    for (uint32_t i = 0; i < w * h; i++)
    {
        LCD_WriteByte(color >> 8);
        LCD_WriteByte(color & 0xFF);
    }

    LCD_CS_HIGH();
}

void ST7735_FillScreen(uint16_t color)
{
    ST7735_FillRect(0, 0, ST7735_WIDTH, ST7735_HEIGHT, color);
}

void ST7735_DrawRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    ST7735_FillRect(x, y, w, 1, color);
    ST7735_FillRect(x, y + h - 1, w, 1, color);
    ST7735_FillRect(x, y, 1, h, color);
    ST7735_FillRect(x + w - 1, y, 1, h, color);
}

void ST7735_WriteChar(uint16_t x, uint16_t y, char ch, uint16_t color, uint16_t bg)
{
    if (ch >= 'a' && ch <= 'z')
    {
        ch = ch - 32;
    }

    if (ch < 32 || ch > 90)
    {
        ch = ' ';
    }

    const uint8_t *bitmap = Font5x7[ch - 32];

    for (uint8_t col = 0; col < 5; col++)
    {
        uint8_t line = bitmap[col];

        for (uint8_t row = 0; row < 7; row++)
        {
            if (line & 0x01)
            {
                ST7735_DrawPixel(x + col, y + row, color);
            }
            else
            {
                ST7735_DrawPixel(x + col, y + row, bg);
            }

            line >>= 1;
        }
    }

    for (uint8_t row = 0; row < 8; row++)
    {
        ST7735_DrawPixel(x + 5, y + row, bg);
    }
}

void ST7735_WriteString(uint16_t x, uint16_t y, const char *str, uint16_t color, uint16_t bg)
{
    while (*str)
    {
        ST7735_WriteChar(x, y, *str, color, bg);
        x += 6;

        if (x > ST7735_WIDTH - 6)
        {
            x = 0;
            y += 8;
        }

        str++;
    }
}