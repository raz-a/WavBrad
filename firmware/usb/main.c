// This file contains the main flow logic for the WavBrad USB controller.

// ---------------------------------------------------------------------------------------- Includes

#include <controller_state.h>
#include <stdbool.h>
#include <stm32f0xx.h>

// ------------------------------------------------------------------------------------------ Macros

#define LOOP() while (true)

#define WAIT_UNTIL(_Expression) \
    do                          \
    {                           \
    } while (!(_Expression))

#define STATE_QUEUE_SIZE 2

_Static_assert((STATE_QUEUE_SIZE & (STATE_QUEUE_SIZE - 1)) == 0,
               "STATE_QUEUE_SIZE must be a power of 2");

#define SQ_NEXT(_Index) (((_Index) + 1) % STATE_QUEUE_SIZE)

// ------------------------------------------------------------------------------------------- Types

typedef struct
{
    ControllerState Buffer[STATE_QUEUE_SIZE];
    volatile uint8_t HeadIndex;
    volatile uint8_t TailIndex;
} StateQueue;

// ----------------------------------------------------------------------------------------- Globals

static StateQueue Queue = {0};

// --------------------------------------------------------------------------- Function Declarations

static void InitializeHighSpeedClock(void);
static void InitializeSpi(void);

static bool SqDequeue(StateQueue *Sq, ControllerState *Out);
// TODO: Remove `unused` once the SPI interrupt handler calls these.
__attribute__((unused)) static ControllerState *SqTail(StateQueue *Sq);
__attribute__((unused)) static bool SqAdvanceTail(StateQueue *Sq);

// -------------------------------------------------------------------------------------------- Main

int main(void)
{
    InitializeHighSpeedClock();
    InitializeSpi();

    // TODO: Init GPIO if needed.
    // TODO: Init USB Module.
    // TODO: Init Tiny USB

    bool stateAvailable = false;
    ControllerState state;

    LOOP()
    {
        // Get latest controller state.
        while (SqDequeue(&Queue, &state))
        {
            stateAvailable = true;
        }

        if (stateAvailable)
        {
            // TODO: Convert state and write it to USB.
            stateAvailable = false;
        }
    }
}

// ----------------------------------------------------------------------------------- uC Components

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

// This routine sets up the SPI module as a slave device with 8-bit frame and input only.
static void InitializeSpi(void)
{
    // TODO: Init SPI Module
}

// ------------------------------------------------------------------------------------- State Queue

// This routine removes the head of the queue and saves it into the Out buffer, if the queue is
// not empty.
static bool SqDequeue(StateQueue *Sq, ControllerState *Out)
{
    uint8_t headIndex = Sq->HeadIndex;
    if (headIndex == Sq->TailIndex)
    {
        return false;
    }

    // Buffer is not volatile. Keep the copy after the Tail check and before the Head update so the
    // correct slot is being read.
    __COMPILER_BARRIER();
    *Out = Sq->Buffer[headIndex];
    __COMPILER_BARRIER();

    Sq->HeadIndex = SQ_NEXT(headIndex);
    return true;
}

// This routine gets the next available tail slot.
static ControllerState *SqTail(StateQueue *Sq)
{
    return &Sq->Buffer[Sq->TailIndex];
}

// This routine publishes a filled tail slot by advancing the queue. If the queue is full, the
// slot is not published and will be overwritten instead.
static bool SqAdvanceTail(StateQueue *Sq)
{
    uint8_t tailIndex = Sq->TailIndex;
    if (SQ_NEXT(tailIndex) == Sq->HeadIndex)
    {
        return false;
    }

    Sq->TailIndex = SQ_NEXT(tailIndex);
    return true;
}

// ------------------------------------------------------------------------------------------- Other

// CMSIS F0 Device Startup calls deprecated `_init()` function and expects that the symbol is
// defined. The linker is given `-nostartfiles` which prevents linking in the CRT files that define
// _init. Define an empty function to account for this symbol.
void _init(void) {}