// -----------------------------------------------------------------------------
// Author: Dr Ian S. Howard
// School of Engineering, Computing and Mathematics
// University of Plymouth
// -----------------------------------------------------------------------------

#include "board.h"

#include "stm32f4xx_hal.h"
#include "serial.h"


// -----------------------------------------------------------------------------
// Private helper functions for this source file.
// These are outside Board_Init().
// -----------------------------------------------------------------------------
namespace
{
    void ClockConfigurationFailed()
    {
        __disable_irq();

        while (1)
        {
            // Stop here if the clock could not be configured.
        }
    }


    void ConfigureSystemClock180MHz()
    {
        // Enable power control and select voltage scale 1.
        __HAL_RCC_PWR_CLK_ENABLE();
        __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

        // Configure the PLL using the internal 16 MHz HSI oscillator.
        //
        // PLL input: 16 MHz / 16 = 1 MHz
        // PLL VCO:    1 MHz * 360 = 360 MHz
        // CPU clock: 360 MHz / 2 = 180 MHz
        RCC_OscInitTypeDef oscillator = {};

        oscillator.OscillatorType = RCC_OSCILLATORTYPE_HSI;
        oscillator.HSIState = RCC_HSI_ON;
        oscillator.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;

        oscillator.PLL.PLLState = RCC_PLL_ON;
        oscillator.PLL.PLLSource = RCC_PLLSOURCE_HSI;
        oscillator.PLL.PLLM = 16U;
        oscillator.PLL.PLLN = 360U;
        oscillator.PLL.PLLP = RCC_PLLP_DIV2;
        oscillator.PLL.PLLQ = 8U;  // Auxiliary clock: 45 MHz; unused here.

        if (HAL_RCC_OscConfig(&oscillator) != HAL_OK)
        {
            ClockConfigurationFailed();
        }

        // Enable overdrive before switching the CPU to 180 MHz.
        if (HAL_PWREx_EnableOverDrive() != HAL_OK)
        {
            ClockConfigurationFailed();
        }

        // Select the PLL and configure the bus clocks.
        RCC_ClkInitTypeDef clocks = {};

        clocks.ClockType = RCC_CLOCKTYPE_SYSCLK |
                           RCC_CLOCKTYPE_HCLK   |
                           RCC_CLOCKTYPE_PCLK1  |
                           RCC_CLOCKTYPE_PCLK2;

        clocks.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
        clocks.AHBCLKDivider = RCC_SYSCLK_DIV1;  // CPU/AHB: 180 MHz
        clocks.APB1CLKDivider = RCC_HCLK_DIV4;   // APB1:     45 MHz
        clocks.APB2CLKDivider = RCC_HCLK_DIV2;   // APB2:     90 MHz

        // Five flash wait states at the Nucleo's normal 3.3 V supply.
        // HAL also updates SystemCoreClock and retains the 1 ms SysTick.
        if (HAL_RCC_ClockConfig(&clocks, FLASH_LATENCY_5) != HAL_OK)
        {
            ClockConfigurationFailed();
        }
    }
}


// -----------------------------------------------------------------------------
// Board initialisation.
// -----------------------------------------------------------------------------
void Board_Init()
{
    // Initialise the HAL and its time base.
    if (HAL_Init() != HAL_OK)
    {
        ClockConfigurationFailed();
    }

    // Configure the CPU and peripheral clocks before initialising drivers.
    ConfigureSystemClock180MHz();

    // Initialise USART3 using the new peripheral clock.
    // printf() is available after this call.
    Serial_Init();
}
