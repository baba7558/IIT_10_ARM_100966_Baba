
#include "main.h"
#include <stdio.h>
#include <string.h>

/* Peripheral handles */
ADC_HandleTypeDef hadc1;
UART_HandleTypeDef huart2;

/* Variables */
uint32_t adc_value = 0;
char uart_buffer[100];

/* ADC thresholds */
#define LOW_THRESHOLD     1500
#define HIGH_THRESHOLD    2800

/* Function prototypes */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_USART2_UART_Init(void);

int main(void)
{
    HAL_Init();

    SystemClock_Config();

    MX_GPIO_Init();
    MX_ADC1_Init();
    MX_USART2_UART_Init();

    while (1)
    {
        /* Start ADC conversion */
        HAL_ADC_Start(&hadc1);

        /* Wait for ADC conversion */
        if (HAL_ADC_PollForConversion(&hadc1, 1000) == HAL_OK)
        {
            /* Read LDR ADC value */
            adc_value = HAL_ADC_GetValue(&hadc1);

            /* First turn OFF all LEDs */
            HAL_GPIO_WritePin(GPIOD,
                              GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14,
                              GPIO_PIN_RESET);

            /* Low light - RED LED ON */
            if (adc_value < LOW_THRESHOLD)
            {
                HAL_GPIO_WritePin(GPIOD,
                                  GPIO_PIN_14,
                                  GPIO_PIN_SET);

                sprintf(uart_buffer,
                        "ADC Value: %lu - LOW LIGHT - RED LED ON\r\n",
                        (unsigned long)adc_value);
            }

            /* Medium light - ORANGE LED ON */
            else if (adc_value <= HIGH_THRESHOLD)
            {
                HAL_GPIO_WritePin(GPIOD,
                                  GPIO_PIN_13,
                                  GPIO_PIN_SET);

                sprintf(uart_buffer,
                        "ADC Value: %lu - MEDIUM LIGHT - ORANGE LED ON\r\n",
                        (unsigned long)adc_value);
            }

            /* High light - GREEN LED ON */
            else
            {
                HAL_GPIO_WritePin(GPIOD,
                                  GPIO_PIN_12,
                                  GPIO_PIN_SET);

                sprintf(uart_buffer,
                        "ADC Value: %lu - HIGH LIGHT - GREEN LED ON\r\n",
                        (unsigned long)adc_value);
            }

            /* Display status through UART */
            HAL_UART_Transmit(&huart2,
                              (uint8_t *)uart_buffer,
                              strlen(uart_buffer),
                              HAL_MAX_DELAY);
        }

        /* Stop ADC */
        HAL_ADC_Stop(&hadc1);

        HAL_Delay(200);
    }
}

/* System Clock Configuration */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    __HAL_RCC_PWR_CLK_ENABLE();

    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;

    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
    RCC_OscInitStruct.PLL.PLLM = 8;
    RCC_OscInitStruct.PLL.PLLN = 50;
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
    RCC_OscInitStruct.PLL.PLLQ = 7;

    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK |
                                  RCC_CLOCKTYPE_SYSCLK |
                                  RCC_CLOCKTYPE_PCLK1 |
                                  RCC_CLOCKTYPE_PCLK2;

    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV8;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
    {
        Error_Handler();
    }
}

/* ADC1 Initialization */
static void MX_ADC1_Init(void)
{
    ADC_ChannelConfTypeDef sConfig = {0};

    hadc1.Instance = ADC1;
    hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
    hadc1.Init.Resolution = ADC_RESOLUTION_12B;
    hadc1.Init.ScanConvMode = DISABLE;
    hadc1.Init.ContinuousConvMode = DISABLE;
    hadc1.Init.DiscontinuousConvMode = DISABLE;
    hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
    hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
    hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
    hadc1.Init.NbrOfConversion = 1;
    hadc1.Init.DMAContinuousRequests = DISABLE;
    hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;

    if (HAL_ADC_Init(&hadc1) != HAL_OK)
    {
        Error_Handler();
    }

    sConfig.Channel = ADC_CHANNEL_0;
    sConfig.Rank = 1;
    sConfig.SamplingTime = ADC_SAMPLETIME_84CYCLES;

    if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
    {
        Error_Handler();
    }
}

/* USART2 Initialization */
static void MX_USART2_UART_Init(void)
{
    huart2.Instance = USART2;
    huart2.Init.BaudRate = 9600;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;

    if (HAL_UART_Init(&huart2) != HAL_OK)
    {
        Error_Handler();
    }
}

/* GPIO Initialization */
static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();

    /* Initially turn OFF all LEDs */
    HAL_GPIO_WritePin(GPIOD,
                      GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14,
                      GPIO_PIN_RESET);

    /* Configure PD12, PD13 and PD14 as outputs */
    GPIO_InitStruct.Pin = GPIO_PIN_12 |
                          GPIO_PIN_13 |
                          GPIO_PIN_14;

    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
}

/* Error Handler */
void Error_Handler(void)
{
    __disable_irq();

    while (1)
    {
    }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
}
#endif
