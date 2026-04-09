
// ELEC1620 Unit 4 - Assessment Template
// Washing Machine Control Panel
//
// IMPORTANT:
// - This project has already been configured for you in the .ioc file.
// - Do not change the pin assignments.
// - Complete the assessment by editing this main.c file only.
// - The hardware pins are already configured, but you must create your own
//   variables, definitions, logic, and control structure as needed.
//
// -----------------------------------------------------------------------------
// PRE-CONFIGURED PIN CONNECTIONS (DO NOT CHANGE)
// -----------------------------------------------------------------------------
//
// LEDs
// PC_0  -> LED1
// PC_1  -> LED2
// PB_0  -> LED3
// PA_4  -> LED4
//
// Buttons
// PC_10 -> Button1
// PC_11 -> Button2
// PD_2  -> Button3
//
// Potentiometers
// PA_5  -> Pot1
// PA_6  -> Pot2
// PA_7  -> Pot3
//
// RGB LED (PWM)
// PB_3  -> RGB channel
// PB_4  -> RGB channel
// PB_5  -> RGB channel
//
// Serial
// PA_2  -> USART2 TX
// PA_3  -> USART2 RX
//
// 7-Segment Display
// PB_1, PB_2, PB_11, PB_12, PA_11, PA_12, PB_14, PB_15
//
// Buzzer
// PA_15 -> PWM output
//
// Sensors
// PC_2  -> LDR  -> ADC1 Channel 3
// PC_3  -> TMP  -> ADC1 Channel 4
// PA_1  -> FSR  -> ADC1 Channel 6

#include "main.h"
#include "adc.h"
#include "usart.h"
#include "gpio.h"
#include "tim.h"
#include <stdio.h>
#include <string.h>


void SystemClock_Config(void);
uint32_t read_adc_channel(uint32_t channel);
void all_segments_off(void);
void all_segments_on(void);
void test_segments_one_by_one(void);
void write_segments_raw(uint8_t value);
void display_hex_digit(uint8_t digit);
void buzzer_play_tone(uint32_t frequency_hz, uint32_t duration_ms);
void buzzer_silence(uint32_t duration_ms);
void play_godfather(void);

// leds
#define LED1_GPIO_Port   GPIOC
#define LED1_Pin         GPIO_PIN_0

#define LED2_GPIO_Port   GPIOC
#define LED2_Pin         GPIO_PIN_1

#define LED3_GPIO_Port   GPIOB
#define LED3_Pin         GPIO_PIN_0

#define LED4_GPIO_Port   GPIOA
#define LED4_Pin         GPIO_PIN_4

// buttons
#define BTN1_GPIO_Port   GPIOC
#define BTN1_Pin         GPIO_PIN_10

#define BTN2_GPIO_Port   GPIOC
#define BTN2_Pin         GPIO_PIN_11

#define BTN3_GPIO_Port   GPIOD
#define BTN3_Pin         GPIO_PIN_2

// Potentiometers
#define POT1_GPIO_Port   GPIOA
#define POT1_Pin         GPIO_PIN_5
#define POT1_ADC_CHANNEL ADC_CHANNEL_10

#define POT2_GPIO_Port   GPIOA
#define POT2_Pin         GPIO_PIN_6
#define POT2_ADC_CHANNEL ADC_CHANNEL_11

#define POT3_GPIO_Port   GPIOA
#define POT3_Pin         GPIO_PIN_7
#define POT3_ADC_CHANNEL ADC_CHANNEL_12

// RGB LED (PWM)
#define RGB_R_GPIO_Port  GPIOB
#define RGB_R_Pin        GPIO_PIN_3

#define RGB_G_GPIO_Port  GPIOB
#define RGB_G_Pin        GPIO_PIN_4

#define RGB_B_GPIO_Port  GPIOB
#define RGB_B_Pin        GPIO_PIN_5

// Serial
#define UART_TX_GPIO_Port GPIOA
#define UART_TX_Pin       GPIO_PIN_2

#define UART_RX_GPIO_Port GPIOA
#define UART_RX_Pin       GPIO_PIN_3

// 7-Segment Display
#define SEG1_GPIO_Port   GPIOB
#define SEG1_Pin         GPIO_PIN_2

#define SEG2_GPIO_Port   GPIOB
#define SEG2_Pin         GPIO_PIN_1

#define SEG3_GPIO_Port   GPIOB
#define SEG3_Pin         GPIO_PIN_15

#define SEG4_GPIO_Port   GPIOB
#define SEG4_Pin         GPIO_PIN_14

#define SEG5_GPIO_Port   GPIOA
#define SEG5_Pin         GPIO_PIN_12

#define SEG6_GPIO_Port   GPIOA
#define SEG6_Pin         GPIO_PIN_11

#define SEG7_GPIO_Port   GPIOB
#define SEG7_Pin         GPIO_PIN_12

#define SEG8_GPIO_Port   GPIOB
#define SEG8_Pin         GPIO_PIN_11

// Buzzer
#define BUZZER_GPIO_Port GPIOA
#define BUZZER_Pin       GPIO_PIN_15

// Sensors
#define LDR_GPIO_Port    GPIOC
#define LDR_Pin          GPIO_PIN_2
#define LDR_ADC_CHANNEL  ADC_CHANNEL_3

#define TMP_GPIO_Port    GPIOC
#define TMP_Pin          GPIO_PIN_3
#define TMP_ADC_CHANNEL  ADC_CHANNEL_4

#define FSR_GPIO_Port    GPIOA
#define FSR_Pin          GPIO_PIN_1
#define FSR_ADC_CHANNEL  ADC_CHANNEL_6

//Pitches
#define REST 0
#define E4   330
#define F4   349
#define FS4  370
#define G4   392
#define GS4  415
#define A4   440
#define AS4  466
#define B4   494
#define C5   523
#define CS5  554
#define D5   587
#define DS4  311
#define D4   294
#define C4   262
#define F5   698
#define E5   659

// Godfather theme
static const uint32_t godfather_melody[] = 
{
E4, A4, A4,
A4, F4, E4,
E4
};

static const uint32_t godfather_durations[] = 
{
    500, 750, 250,
    500, 375, 125,
    700
};

uint8_t hexDigits[16] =
{
    0x3F,   // 0
    0x06,   // 1
    0x5B,   // 2
    0x4F,   // 3
    0x66,   // 4
    0x6D,   // 5
    0x7D,   // 6
    0x07,   // 7
    0x7F,   // 8
    0x67,   // 9
    0x77,   // A
    0x7C,   // b
    0x39,   // C
    0xDE,   // d
    0x79,   // E
    0x71    // F
};

static uint8_t powered_on = 0;

static void power_on_sequence(void)
{
    HAL_Delay(50);

    /* Flash all segments on */
    all_segments_on();
    HAL_Delay(600); 
    all_segments_off();
    HAL_Delay(200);

    /* Test each segment one-by-one */
    test_segments_one_by_one();
}

static void wait_btn1_release(void)
{
    while (HAL_GPIO_ReadPin(BTN1_GPIO_Port, BTN1_Pin) == GPIO_PIN_RESET)
    {
        HAL_Delay(10);
    }
    HAL_Delay(50); /* settling time */
}

int main(void)
{
  HAL_Init();
  SystemClock_Config();

  MX_GPIO_Init();
  MX_USART2_UART_Init();
  MX_ADC1_Init();
  MX_TIM2_Init();

  char msg[200];
  sprintf(msg, "ELEC1620 Unit 4 Assessment\r\n");
  HAL_UART_Transmit(&huart2, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);

  /* ================= STUDENT EDIT START =================

     Minimum required functions:
     1) Power function
     2) Wash cycle selection function
     3) Parameter check function
     4) Run function
     5) Status interface function (serial output)

     Notes:
     - The pin assignments are already configured for you.
     - You should create your own variable definitions and program logic.
     - You may add helper variables and helper functions if needed.

     Example interpretation:
     - Button1 = Power ON/OFF
     - Button2 = Change wash cycle
     - Button3 = Start / Run
     - Sensors = parameter checks
     - LEDs / serial output = status indication */

  while (1)
  {
 /* --- Poll Button1 for power toggle --- */
  if (HAL_GPIO_ReadPin(BTN1_GPIO_Port, BTN1_Pin) == GPIO_PIN_RESET)
 {
  HAL_Delay(30); /* debounce */

  if (HAL_GPIO_ReadPin(BTN1_GPIO_Port, BTN1_Pin) == GPIO_PIN_RESET)
  {
  wait_btn1_release();

  if (!powered_on)
  {
  /* ---- POWER ON ---- */
  powered_on = 1;

  sprintf(msg, "Power ON\r\n");
  HAL_UART_Transmit(&huart2, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
  
  MX_TIM2_Init();
  /* Start PWM on TIM2 Channel 1 */
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
  play_godfather();
  /* Turn the buzzer off after the startup melody */
  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);


  power_on_sequence();

  display_hex_digit(0);
  
  }
  else
  {
   /* ---- POWER OFF ---- */
  powered_on = 0;

  sprintf(msg, "Power OFF\r\n");
  HAL_UART_Transmit(&huart2, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);

  all_segments_off();
  }
  }
  }
  HAL_Delay(200);
  }
}

//Intro Buzzer code (Btn1 = power on, play melody, then silence)

void buzzer_play_tone(uint32_t frequency_hz, uint32_t duration_ms)
{
  uint32_t prescaler = 79;
  uint32_t period;

  if (frequency_hz == 0)
  {
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);
    HAL_Delay(duration_ms);
    return;
  }

  /*
   With prescaler = 79, the timer tick is approximately 1 MHz
   when the timer clock is 80 MHz.
  */
  period = (1000000U / frequency_hz) - 1U;

  __HAL_TIM_SET_PRESCALER(&htim2, prescaler);
  __HAL_TIM_SET_AUTORELOAD(&htim2, period);
  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, (period + 1U) / 2U);

  HAL_Delay(duration_ms);

  /* Brief gap between notes */
  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);
  HAL_Delay(30);
};

void buzzer_silence(uint32_t duration_ms)
{
  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);
  HAL_Delay(duration_ms);
};

void play_godfather(void)
{
int size = sizeof(godfather_melody) / sizeof(uint32_t);
for (int i = 0; i < size; i++)
{
if (godfather_melody[i] == REST)
{
buzzer_silence(godfather_durations[i]);
}
else
{
buzzer_play_tone(godfather_melody[i], godfather_durations[i]);
}
}
}

//Intro 7-segment display code (Btn1 = power on, flash all segments, then test each segment one-by-one)

void all_segments_off(void)
{
  HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(SEG7_GPIO_Port, SEG7_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(SEG8_GPIO_Port, SEG8_Pin, GPIO_PIN_RESET);
}

void all_segments_on(void)
{
  HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(SEG7_GPIO_Port, SEG7_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(SEG8_GPIO_Port, SEG8_Pin, GPIO_PIN_SET);
}

void test_segments_one_by_one(void)
{
  all_segments_off();

  /* Segment 1 */
  HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, GPIO_PIN_SET);
  HAL_Delay(100);
  all_segments_off();
  HAL_Delay(50);

  /* Segment 2 */
  HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, GPIO_PIN_SET);
  HAL_Delay(100);
  all_segments_off();
  HAL_Delay(50);

  /* Segment 3 */
  HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, GPIO_PIN_SET);
  HAL_Delay(100);
  all_segments_off();
  HAL_Delay(50);

  /* Segment 4 */
  HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, GPIO_PIN_SET);
  HAL_Delay(100);
  all_segments_off();
  HAL_Delay(50);

  /* Segment 5 */
  HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, GPIO_PIN_SET);
  HAL_Delay(100);
  all_segments_off();
  HAL_Delay(50);

  /* Segment 6 */
  HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, GPIO_PIN_SET);
  HAL_Delay(100);
  all_segments_off();
  HAL_Delay(50);

  /* Segment 7 */
  HAL_GPIO_WritePin(SEG7_GPIO_Port, SEG7_Pin, GPIO_PIN_SET);
  HAL_Delay(100);
  all_segments_off();
  HAL_Delay(50);

  /* Decimal Point */
  HAL_GPIO_WritePin(SEG8_GPIO_Port, SEG8_Pin, GPIO_PIN_SET);
  HAL_Delay(100);
  all_segments_off();
  HAL_Delay(50);

  HAL_Delay(300);
}

void write_segments_raw(uint8_t value)
{
  /*
   This function writes each bit in 'value' to one output pin.

   bit0 controls Segment 1
   bit1 controls Segment 2
   bit2 controls Segment 3
   bit3 controls Segment 4
   bit4 controls Segment 5
   bit5 controls Segment 6
   bit6 controls Segment 7
   bit7 controls Decimal Point
  */
  HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, (value & (1 << 0)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, (value & (1 << 1)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, (value & (1 << 2)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, (value & (1 << 3)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, (value & (1 << 4)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(SEG7_GPIO_Port, SEG7_Pin, (value & (1 << 5)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(SEG8_GPIO_Port, SEG8_Pin, (value & (1 << 6)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, (value & (1 << 7)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  
}

void display_hex_digit(uint8_t digit)
{
  if (digit < 16)
  {
    write_segments_raw(hexDigits[digit]);
  }
}

//System Clock Configuration & ADC reading function (for sensors)

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 10;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;

  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                              | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

uint32_t read_adc_channel(uint32_t channel)
{
  ADC_ChannelConfTypeDef sConfig = {0};
  uint32_t value = 0;

  sConfig.Channel = channel;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_47CYCLES_5;
  sConfig.SingleDiff = ADC_SINGLE_ENDED;
  sConfig.OffsetNumber = ADC_OFFSET_NONE;
  sConfig.Offset = 0;

  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  HAL_ADC_Start(&hadc1);

  if (HAL_ADC_PollForConversion(&hadc1, 100) == HAL_OK)
  {
    value = HAL_ADC_GetValue(&hadc1);
  }

  HAL_ADC_Stop(&hadc1);

  return value;
}