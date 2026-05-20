#include "watch_ui.h"
#include "st7735_soft.h"

typedef enum
{
    PAGE_HOME = 0,
    PAGE_MENU,
    PAGE_HEART,
    PAGE_SPORT,
    PAGE_WEATHER,
    PAGE_SETTING,
    PAGE_ABOUT
} WatchPage_t;

static WatchPage_t current_page = PAGE_HOME;
static uint8_t menu_index = 0;

static const char *menu_items[] =
{
    "HEART",
    "SPORT",
    "WEATHER",
    "SETTING",
    "ABOUT"
};

#define MENU_COUNT 5
static void Draw_KeyHint(const char *hint)
{
    ST7735_FillRect(0, 144, 128, 16, COLOR_DARK);
    ST7735_WriteString(4, 148, hint, COLOR_WHITE, COLOR_DARK);
}
static void Draw_MenuItem(uint8_t i, uint8_t selected)
{
    uint16_t y = 40 + i * 20;

    if (selected)
    {
        ST7735_FillRect(6, y - 2, 116, 17, COLOR_BLUE);
        ST7735_WriteString(14, y + 2, menu_items[i], COLOR_WHITE, COLOR_BLUE);
    }
    else
    {
        ST7735_FillRect(6, y - 2, 116, 17, COLOR_BLACK);
        ST7735_DrawRect(6, y - 2, 116, 17, COLOR_GRAY);
        ST7735_WriteString(14, y + 2, menu_items[i], COLOR_WHITE, COLOR_BLACK);
    }
}
static void Draw_StatusBar(void)
{
    ST7735_FillRect(0, 0, 128, 16, COLOR_DARK);

    ST7735_WriteString(4, 4, "12:30", COLOR_WHITE, COLOR_DARK);

    ST7735_DrawRect(104, 4, 18, 8, COLOR_WHITE);
    ST7735_FillRect(122, 6, 2, 4, COLOR_WHITE);
    ST7735_FillRect(106, 6, 12, 4, COLOR_GREEN);
}

static void Draw_Home(void)
{
    ST7735_FillScreen(COLOR_BLACK);
    Draw_StatusBar();

    ST7735_WriteString(26, 34, "SMART", COLOR_CYAN, COLOR_BLACK);
    ST7735_WriteString(26, 48, "WATCH", COLOR_CYAN, COLOR_BLACK);

    ST7735_DrawRect(16, 75, 96, 42, COLOR_BLUE);
    ST7735_WriteString(31, 88, "KEY1 MENU", COLOR_WHITE, COLOR_BLACK);

    ST7735_WriteString(22, 124, "2026-05-05", COLOR_GRAY, COLOR_BLACK);

    Draw_KeyHint("K1 MENU");
}

static void Draw_Menu(void)
{
    ST7735_FillScreen(COLOR_BLACK);
    Draw_StatusBar();

    ST7735_WriteString(8, 22, "MENU", COLOR_YELLOW, COLOR_BLACK);

    for (uint8_t i = 0; i < MENU_COUNT; i++)
    {
        Draw_MenuItem(i, i == menu_index);
    }

    Draw_KeyHint("K0 NEXT K1 OK K2 BACK");
}

static void Draw_Heart(void)
{
    ST7735_FillScreen(COLOR_BLACK);
    Draw_StatusBar();

    ST7735_WriteString(20, 32, "HEART RATE", COLOR_RED, COLOR_BLACK);
    ST7735_DrawRect(24, 62, 80, 46, COLOR_RED);
    ST7735_WriteString(42, 78, "-- BPM", COLOR_WHITE, COLOR_BLACK);

    Draw_KeyHint("K2 BACK");
}

static void Draw_Sport(void)
{
    ST7735_FillScreen(COLOR_BLACK);
    Draw_StatusBar();

    ST7735_WriteString(34, 32, "SPORT", COLOR_GREEN, COLOR_BLACK);
    ST7735_WriteString(20, 65, "STEPS", COLOR_WHITE, COLOR_BLACK);
    ST7735_WriteString(20, 85, "0000", COLOR_CYAN, COLOR_BLACK);

    Draw_KeyHint("K2 BACK");
}

static void Draw_Weather(void)
{
    ST7735_FillScreen(COLOR_BLACK);
    Draw_StatusBar();

    ST7735_WriteString(28, 32, "WEATHER", COLOR_CYAN, COLOR_BLACK);
    ST7735_WriteString(20, 65, "TEMP: --C", COLOR_WHITE, COLOR_BLACK);
    ST7735_WriteString(20, 85, "SUNNY", COLOR_YELLOW, COLOR_BLACK);

    Draw_KeyHint("K2 BACK");
}

static void Draw_Setting(void)
{
    ST7735_FillScreen(COLOR_BLACK);
    Draw_StatusBar();

    ST7735_WriteString(26, 32, "SETTING", COLOR_YELLOW, COLOR_BLACK);
    ST7735_WriteString(16, 65, "BRIGHTNESS", COLOR_WHITE, COLOR_BLACK);

    ST7735_DrawRect(16, 90, 96, 10, COLOR_WHITE);
    ST7735_FillRect(18, 92, 50, 6, COLOR_YELLOW);

    Draw_KeyHint("K2 BACK");
}

static void Draw_About(void)
{
    ST7735_FillScreen(COLOR_BLACK);
    Draw_StatusBar();

    ST7735_WriteString(40, 32, "ABOUT", COLOR_MAGENTA, COLOR_BLACK);
    ST7735_WriteString(14, 65, "H750 WATCH", COLOR_WHITE, COLOR_BLACK);
    ST7735_WriteString(14, 85, "ST7735 DEMO", COLOR_WHITE, COLOR_BLACK);
    ST7735_WriteString(14, 105, "VERSION 1.0", COLOR_GRAY, COLOR_BLACK);

    Draw_KeyHint("K2 BACK");
}

static void WatchUI_DrawCurrentPage(void)
{
    switch (current_page)
    {
        case PAGE_HOME:
            Draw_Home();
            break;

        case PAGE_MENU:
            Draw_Menu();
            break;

        case PAGE_HEART:
            Draw_Heart();
            break;

        case PAGE_SPORT:
            Draw_Sport();
            break;

        case PAGE_WEATHER:
            Draw_Weather();
            break;

        case PAGE_SETTING:
            Draw_Setting();
            break;

        case PAGE_ABOUT:
            Draw_About();
            break;

        default:
            Draw_Home();
            break;
    }
}

void WatchUI_Init(void)
{
    current_page = PAGE_HOME;
    menu_index = 0;
    WatchUI_DrawCurrentPage();
}

void WatchUI_Update(KeyEvent_t key)
{
    if (key == KEY_EVENT_NONE)
    {
        return;
    }

    if (current_page == PAGE_HOME)
    {
        if (key == KEY_EVENT_ENTER || key == KEY_EVENT_NEXT)
        {
            current_page = PAGE_MENU;
            WatchUI_DrawCurrentPage();
        }
    }
    else if (current_page == PAGE_MENU)
    {
        if (key == KEY_EVENT_NEXT)
{
    uint8_t old_index = menu_index;

    menu_index++;

    if (menu_index >= MENU_COUNT)
    {
        menu_index = 0;
    }

    Draw_MenuItem(old_index, 0);
    Draw_MenuItem(menu_index, 1);
}
        else if (key == KEY_EVENT_ENTER)
        {
            switch (menu_index)
            {
                case 0:
                    current_page = PAGE_HEART;
                    break;

                case 1:
                    current_page = PAGE_SPORT;
                    break;

                case 2:
                    current_page = PAGE_WEATHER;
                    break;

                case 3:
                    current_page = PAGE_SETTING;
                    break;

                case 4:
                    current_page = PAGE_ABOUT;
                    break;

                default:
                    current_page = PAGE_MENU;
                    break;
            }

            WatchUI_DrawCurrentPage();
        }
        else if (key == KEY_EVENT_BACK)
        {
            current_page = PAGE_HOME;
            WatchUI_DrawCurrentPage();
        }
    }
    else
    {
        if (key == KEY_EVENT_BACK)
        {
            current_page = PAGE_MENU;
            WatchUI_DrawCurrentPage();
        }
    }
}