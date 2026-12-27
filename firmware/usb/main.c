// This file contains the main flow logic for the WavBrad USB controller.

// ---------------------------------------------------------------------------------------- Includes

#include <stdbool.h>
#include <stm32f0xx.h>

// ------------------------------------------------------------------------------------------ Macros

#define LOOP() while (true)

#define WAIT_UNTIL(_Expression) \
    do                          \
    {                           \
    } while (!(_Expression))

// --------------------------------------------------------------------------- Function Declarations

static void InitializeHighSpeedClock(void);

// ---------------------------------------------------------------------------- Function Definitions

int main(void)
{
    InitializeHighSpeedClock();

    // TODO: Init SPI Module
    // TODO: Init GPIO if needed.
    // TODO: Init USB Module.
    // TODO: Init Tiny USB

    LOOP()
    {
        // TODO: Handle new packet available.
    }
}

// This routine turns on the 48 MHz internal clock source and sets the system clock to this source.
// Once the clock is set, the Clock Recovery System is enabled to ensure sufficient clock accuracy
// for use with USB.
static void InitializeHighSpeedClock(void)
{
    // Flash needs 1 wait state above 24 MHz. Must be set before raising the clock.
    // Enable the instruction prefetch block to improve performance of typical instruction fetch.
    WRITE_REG(FLASH->ACR, FLASH_ACR_PRFTBE | FLASH_ACR_LATENCY);

    // Enable HSI48 and wait for it to stabilize.
    SET_BIT(RCC->CR2, RCC_CR2_HSI48ON);
    WAIT_UNTIL(READ_BIT(RCC->CR2, RCC_CR2_HSI48RDY));

    // Switch system clock source to HSI48 and wait until the hardware reports the switch.
    MODIFY_REG(RCC->CFGR, RCC_CFGR_SW, RCC_CFGR_SW_HSI48);
    WAIT_UNTIL(READ_BIT(RCC->CFGR, RCC_CFGR_SWS) == RCC_CFGR_SWS_HSI48);

    SystemCoreClock = 48000000;

    // Enable clock for CRS.
    SET_BIT(RCC->APB1ENR, RCC_APB1ENR_CRSEN);

    // Enable CRS and set automatic trim calculation.
    SET_BIT(CRS->CR, CRS_CR_AUTOTRIMEN | CRS_CR_CEN);
}

// CMSIS F0 Device Startup calls deprecated `_init()` function and expects that the symbol is
// defined. The linker is given `-nostartfiles` which prevents linking in the CRT files that define
// _init. Define an empty function to account for this symbol.
void _init(void) {}