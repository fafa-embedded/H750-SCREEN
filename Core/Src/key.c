#include "key.h"

void Key_Init(void)
{
    /* GPIO 已经由 CubeMX 初始化 */
}

static uint8_t Key_IsPressed(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    return HAL_GPIO_ReadPin(GPIOx, GPIO_Pin) == GPIO_PIN_RESET;
}

KeyEvent_t Key_Scan(void)
{
    static uint8_t key0_last = 0;
    static uint8_t key1_last = 0;
    static uint8_t key2_last = 0;

    uint8_t key0_now = Key_IsPressed(KEY0_GPIO_Port, KEY0_Pin);
    uint8_t key1_now = Key_IsPressed(KEY1_GPIO_Port, KEY1_Pin);
    uint8_t key2_now = Key_IsPressed(KEY2_GPIO_Port, KEY2_Pin);

    if (key0_now && !key0_last)
    {
        HAL_Delay(8);
        key0_last = 1;
        return KEY_EVENT_NEXT;
    }

    if (!key0_now)
    {
        key0_last = 0;
    }

    if (key1_now && !key1_last)
    {
        HAL_Delay(8);
        key1_last = 1;
        return KEY_EVENT_ENTER;
    }

    if (!key1_now)
    {
        key1_last = 0;
    }

    if (key2_now && !key2_last)
    {
        HAL_Delay(8);
        key2_last = 1;
        return KEY_EVENT_BACK;
    }

    if (!key2_now)
    {
        key2_last = 0;
    }

    return KEY_EVENT_NONE;
}