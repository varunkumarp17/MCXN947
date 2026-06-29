#include <stdio.h>
#include "fsl_debug_console.h"
#include "board.h"
#include "fsl_lpi2c.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_common.h"

// ===== CONFIGURATION =====
#define I2C_MASTER              LPI2C4
#define I2C_MASTER_CLOCK_FREQ   CLOCK_GetLPFlexCommClkFreq(4)
#define AS1115_ADDR             0x00
#define I2C_BAUDRATE            100000U

// ===== Delay Function =====
void delayMs(uint32_t ms)
{
    SDK_DelayAtLeastUs(ms * 1000U, CLOCK_GetCoreSysClkFreq());
}

// ===== Write to AS1115 Register =====
void AS1115_WriteRegister(uint8_t reg, uint8_t data)
{
    uint8_t txData[2] = {reg, data};

    status_t status = LPI2C_MasterStart(I2C_MASTER, AS1115_ADDR, kLPI2C_Write);
    if (status != kStatus_Success) return;

    status = LPI2C_MasterSend(I2C_MASTER, txData, 2);
    if (status != kStatus_Success) return;

    LPI2C_MasterStop(I2C_MASTER);
}

// ===== AS1115 Initialization =====
void AS1115_Setup(void)
{
    AS1115_WriteRegister(0x0F, 0x00);  // Display test: off
    AS1115_WriteRegister(0x0C, 0x01);  // Normal operation
    AS1115_WriteRegister(0x0B, 0x07);  // Scan limit: display all 8 digits
    AS1115_WriteRegister(0x0A, 0x0F);  // Max brightness
    AS1115_WriteRegister(0x09, 0x00);  // No decode mode
}

// ===== MAIN =====
int main(void)
{
    lpi2c_master_config_t masterConfig;

    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitDebugConsole();

    PRINTF("AS1115 Retro Click LED Blink Demo\r\n");

    // I2C init
    LPI2C_MasterGetDefaultConfig(&masterConfig);
    masterConfig.baudRate_Hz = I2C_BAUDRATE;
    LPI2C_MasterInit(I2C_MASTER, &masterConfig, I2C_MASTER_CLOCK_FREQ);

    // AS1115 setup
    AS1115_Setup();

    while (1)
    {
        // Write full LEDs ON for all 8 rows
        for (uint8_t row = 1; row <= 8; row++)
        {
            AS1115_WriteRegister(row, 0xFF);
            delayMs(10);
        }

        delayMs(300); // stay ON

        // Clear display
        for (uint8_t row = 1; row <= 8; row++)
        {
            AS1115_WriteRegister(row, 0x00);
            delayMs(10);
        }

        delayMs(300); // stay OFF
    }
}
