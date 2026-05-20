#ifndef __KEY_H
#define __KEY_H

#include "main.h"

typedef enum
{
    KEY_EVENT_NONE = 0,
    KEY_EVENT_NEXT,
    KEY_EVENT_ENTER,
    KEY_EVENT_BACK
} KeyEvent_t;

void Key_Init(void);
KeyEvent_t Key_Scan(void);

#endif