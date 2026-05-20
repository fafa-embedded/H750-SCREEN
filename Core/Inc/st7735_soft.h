#ifndef __ST7735_SOFT_H
#define __ST7735_SOFT_H

#include "main.h"
#include <stdint.h>

#define ST7735_WIDTH   128
#define ST7735_HEIGHT  160

#define COLOR_BLACK    0x0000
#define COLOR_WHITE    0xFFFF
#define COLOR_RED      0xF800
#define COLOR_GREEN    0x07E0
#define COLOR_BLUE     0x001F
#define COLOR_YELLOW   0xFFE0
#define COLOR_CYAN     0x07FF
#define COLOR_MAGENTA  0xF81F
#define COLOR_GRAY     0x8410
#define COLOR_DARK     0x2104
#define COLOR_ORANGE   0xFD20

void ST7735_Init(void);
void ST7735_FillScreen(uint16_t color);
void ST7735_DrawPixel(uint16_t x, uint16_t y, uint16_t color);
void ST7735_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void ST7735_DrawRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);

void ST7735_WriteChar(uint16_t x, uint16_t y, char ch, uint16_t color, uint16_t bg);
void ST7735_WriteString(uint16_t x, uint16_t y, const char *str, uint16_t color, uint16_t bg);

#endif