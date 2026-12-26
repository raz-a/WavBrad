// This file contains definitions for the Gamecube controller state packet sent over SPI.

#pragma once

#include <stdint.h>

#pragma pack(push, 1)

typedef struct
{
    int8_t AnalogStickX;
    int8_t AnalogStickY;
    int8_t CStickX;
    int8_t CStickY;
    uint8_t LButtonAnalog;
    uint8_t RButtonAnalog;
    uint8_t Buttons;
    uint8_t Dpad;
} ControllerState;

#pragma pack(pop)

// Buttons Fields
#define CS_A_BUTTON (1 << 0)
#define CS_B_BUTTON (1 << 1)
#define CS_X_BUTTON (1 << 2)
#define CS_Y_BUTTON (1 << 3)
#define CS_L_BUTTON (1 << 4)
#define CS_R_BUTTON (1 << 5)
#define CS_Z_BUTTON (1 << 6)
#define CS_START_BUTTON (1 << 7)

// Dpad Fields
#define CS_DPAD_UP (1 << 0)
#define CS_DPAD_RIGHT (1 << 1)
#define CS_DPAD_DOWN (1 << 2)
#define CS_DPAD_LEFT (1 << 3)
