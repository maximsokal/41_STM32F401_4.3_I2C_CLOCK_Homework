/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "i2c.h"
#include "rtc.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define SSD1306_I2C_ADDR   (0x3C << 1)
#define SSD1306_WIDTH      128U
#define SSD1306_HEIGHT     64U
#define SSD1306_PAGES      8U
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
static uint8_t ssd1306_buffer[SSD1306_WIDTH * SSD1306_PAGES];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
static HAL_StatusTypeDef SSD1306_WriteCommands(const uint8_t *commands, uint16_t length);
static HAL_StatusTypeDef SSD1306_Init(void);
static void SSD1306_Clear(void);
static void SSD1306_DrawPixel(uint8_t x, uint8_t y, uint8_t on);
static void SSD1306_DrawChar(uint8_t x, uint8_t y, char c, uint8_t scale);
static void SSD1306_DrawString(uint8_t x, uint8_t y, const char *text, uint8_t scale);
static HAL_StatusTypeDef SSD1306_Update(void);
static HAL_StatusTypeDef Clock_Render(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */


/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_RTC_Init();
/* USER CODE BEGIN 2 */

if (HAL_I2C_IsDeviceReady(&hi2c1, SSD1306_I2C_ADDR, 3, 100) != HAL_OK)
{
  Error_Handler();
}

if (SSD1306_Init() != HAL_OK)
{
  Error_Handler();
}

SSD1306_Clear();

if (SSD1306_Update() != HAL_OK)
{
  Error_Handler();
}

/* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

    if (Clock_Render() != HAL_OK)
    {
      Error_Handler();
    }

    HAL_Delay(500);
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_LSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* 5x7 font: digits 0..9 */
static const uint8_t font_digits[10][5] =
{
  {0x3E, 0x51, 0x49, 0x45, 0x3E}, /* 0 */
  {0x00, 0x42, 0x7F, 0x40, 0x00}, /* 1 */
  {0x42, 0x61, 0x51, 0x49, 0x46}, /* 2 */
  {0x21, 0x41, 0x45, 0x4B, 0x31}, /* 3 */
  {0x18, 0x14, 0x12, 0x7F, 0x10}, /* 4 */
  {0x27, 0x45, 0x45, 0x45, 0x39}, /* 5 */
  {0x3C, 0x4A, 0x49, 0x49, 0x30}, /* 6 */
  {0x01, 0x71, 0x09, 0x05, 0x03}, /* 7 */
  {0x36, 0x49, 0x49, 0x49, 0x36}, /* 8 */
  {0x06, 0x49, 0x49, 0x29, 0x1E}  /* 9 */
};

/* 5x7 font: A..Z */
static const uint8_t font_letters[26][5] =
{
  {0x7E, 0x11, 0x11, 0x11, 0x7E}, /* A */
  {0x7F, 0x49, 0x49, 0x49, 0x36}, /* B */
  {0x3E, 0x41, 0x41, 0x41, 0x22}, /* C */
  {0x7F, 0x41, 0x41, 0x22, 0x1C}, /* D */
  {0x7F, 0x49, 0x49, 0x49, 0x41}, /* E */
  {0x7F, 0x09, 0x09, 0x09, 0x01}, /* F */
  {0x3E, 0x41, 0x49, 0x49, 0x7A}, /* G */
  {0x7F, 0x08, 0x08, 0x08, 0x7F}, /* H */
  {0x00, 0x41, 0x7F, 0x41, 0x00}, /* I */
  {0x20, 0x40, 0x41, 0x3F, 0x01}, /* J */
  {0x7F, 0x08, 0x14, 0x22, 0x41}, /* K */
  {0x7F, 0x40, 0x40, 0x40, 0x40}, /* L */
  {0x7F, 0x02, 0x0C, 0x02, 0x7F}, /* M */
  {0x7F, 0x04, 0x08, 0x10, 0x7F}, /* N */
  {0x3E, 0x41, 0x41, 0x41, 0x3E}, /* O */
  {0x7F, 0x09, 0x09, 0x09, 0x06}, /* P */
  {0x3E, 0x41, 0x51, 0x21, 0x5E}, /* Q */
  {0x7F, 0x09, 0x19, 0x29, 0x46}, /* R */
  {0x46, 0x49, 0x49, 0x49, 0x31}, /* S */
  {0x01, 0x01, 0x7F, 0x01, 0x01}, /* T */
  {0x3F, 0x40, 0x40, 0x40, 0x3F}, /* U */
  {0x1F, 0x20, 0x40, 0x20, 0x1F}, /* V */
  {0x3F, 0x40, 0x38, 0x40, 0x3F}, /* W */
  {0x63, 0x14, 0x08, 0x14, 0x63}, /* X */
  {0x07, 0x08, 0x70, 0x08, 0x07}, /* Y */
  {0x61, 0x51, 0x49, 0x45, 0x43}  /* Z */
};

static const uint8_t glyph_space[5] =
{
  0x00, 0x00, 0x00, 0x00, 0x00
};

static const uint8_t glyph_colon[5] =
{
  0x00, 0x36, 0x36, 0x00, 0x00
};

static const uint8_t glyph_dot[5] =
{
  0x00, 0x00, 0x00, 0x60, 0x60
};


static const uint8_t *Font5x7_Get(char c)
{
  if (c >= 'a' && c <= 'z')
  {
    c = (char)(c - 'a' + 'A');
  }

  if (c >= '0' && c <= '9')
  {
    return font_digits[c - '0'];
  }

  if (c >= 'A' && c <= 'Z')
  {
    return font_letters[c - 'A'];
  }

  if (c == ':')
  {
    return glyph_colon;
  }

  if (c == '.')
  {
    return glyph_dot;
  }

  return glyph_space;
}


static const char *RTC_WeekDayName(uint8_t week_day)
{
  switch (week_day)
  {
    case RTC_WEEKDAY_MONDAY:    return "Mon";
    case RTC_WEEKDAY_TUESDAY:   return "Tue";
    case RTC_WEEKDAY_WEDNESDAY: return "Wed";
    case RTC_WEEKDAY_THURSDAY:  return "Thu";
    case RTC_WEEKDAY_FRIDAY:    return "Fri";
    case RTC_WEEKDAY_SATURDAY:  return "Sat";
    case RTC_WEEKDAY_SUNDAY:    return "Sun";
    default:                     return "???";
  }
}


static HAL_StatusTypeDef SSD1306_WriteCommands(
    const uint8_t *commands,
    uint16_t length)
{
  uint8_t packet[40];

  if (commands == NULL || length == 0 || length > 39)
  {
    return HAL_ERROR;
  }

  packet[0] = 0x00; /* Control byte: command */

  memcpy(&packet[1], commands, length);

  return HAL_I2C_Master_Transmit(
      &hi2c1,
      SSD1306_I2C_ADDR,
      packet,
      length + 1,
      100);
}


static HAL_StatusTypeDef SSD1306_Init(void)
{
  static const uint8_t commands[] =
  {
    0xAE,             /* Display OFF */

    0xD5, 0x80,       /* Display clock */
    0xA8, 0x3F,       /* Multiplex ratio = 64 */
    0xD3, 0x00,       /* Display offset = 0 */
    0x40,             /* Start line = 0 */

    0x8D, 0x14,       /* Charge pump ON */

    0x20, 0x00,       /* Horizontal addressing mode */

    0xA1,             /* Segment remap */
    0xC8,             /* COM scan direction */

    0xDA, 0x12,       /* COM pins for 128x64 */

    0x81, 0x7F,       /* Contrast */
    0xD9, 0xF1,       /* Pre-charge */
    0xDB, 0x20,       /* VCOMH */

    0xA4,             /* Display follows RAM */
    0xA6,             /* Normal display */

    0xAF              /* Display ON */
  };

  return SSD1306_WriteCommands(commands, sizeof(commands));
}


static void SSD1306_Clear(void)
{
  memset(ssd1306_buffer, 0, sizeof(ssd1306_buffer));
}


static void SSD1306_DrawPixel(
    uint8_t x,
    uint8_t y,
    uint8_t on)
{
  if (x >= SSD1306_WIDTH || y >= SSD1306_HEIGHT)
  {
    return;
  }

  uint16_t index =
      (uint16_t)x +
      ((uint16_t)(y / 8U) * SSD1306_WIDTH);

  uint8_t mask = (uint8_t)(1U << (y & 7U));

  if (on)
  {
    ssd1306_buffer[index] |= mask;
  }
  else
  {
    ssd1306_buffer[index] &= (uint8_t)~mask;
  }
}


static void SSD1306_DrawChar(
    uint8_t x,
    uint8_t y,
    char c,
    uint8_t scale)
{
  const uint8_t *glyph = Font5x7_Get(c);

  if (scale == 0)
  {
    scale = 1;
  }

  for (uint8_t column = 0; column < 5; ++column)
  {
    uint8_t bits = glyph[column];

    for (uint8_t row = 0; row < 7; ++row)
    {
      if ((bits & (1U << row)) != 0)
      {
        for (uint8_t dx = 0; dx < scale; ++dx)
        {
          for (uint8_t dy = 0; dy < scale; ++dy)
          {
            SSD1306_DrawPixel(
                (uint8_t)(x + column * scale + dx),
                (uint8_t)(y + row * scale + dy),
                1);
          }
        }
      }
    }
  }
}


static void SSD1306_DrawString(
    uint8_t x,
    uint8_t y,
    const char *text,
    uint8_t scale)
{
  if (text == NULL)
  {
    return;
  }

  while (*text != '\0')
  {
    SSD1306_DrawChar(x, y, *text, scale);

    x = (uint8_t)(x + 6U * scale);

    ++text;
  }
}


static HAL_StatusTypeDef SSD1306_Update(void)
{
  uint8_t packet[129];

  packet[0] = 0x40; /* Control byte: display data */

  for (uint8_t page = 0; page < SSD1306_PAGES; ++page)
  {
    uint8_t address_commands[] =
    {
      0x21, 0x00, 0x7F, /* Column 0..127 */
      0x22, page, page   /* Current page only */
    };

    if (SSD1306_WriteCommands(
            address_commands,
            sizeof(address_commands)) != HAL_OK)
    {
      return HAL_ERROR;
    }

    memcpy(
        &packet[1],
        &ssd1306_buffer[(uint16_t)page * SSD1306_WIDTH],
        SSD1306_WIDTH);

    if (HAL_I2C_Master_Transmit(
            &hi2c1,
            SSD1306_I2C_ADDR,
            packet,
            sizeof(packet),
            100) != HAL_OK)
    {
      return HAL_ERROR;
    }
  }

  return HAL_OK;
}


static HAL_StatusTypeDef Clock_Render(void)
{
  RTC_TimeTypeDef time = {0};
  RTC_DateTypeDef date = {0};

  char time_text[12];
  char date_text[16];

  /*
   * Для STM32 RTC важливий порядок:
   * спочатку GetTime(), потім GetDate().
   */
  if (HAL_RTC_GetTime(
          &hrtc,
          &time,
          RTC_FORMAT_BIN) != HAL_OK)
  {
    return HAL_ERROR;
  }

  if (HAL_RTC_GetDate(
          &hrtc,
          &date,
          RTC_FORMAT_BIN) != HAL_OK)
  {
    return HAL_ERROR;
  }

  snprintf(
      time_text,
      sizeof(time_text),
      "%02u:%02u:%02u",
      (unsigned)time.Hours,
      (unsigned)time.Minutes,
      (unsigned)time.Seconds);

  snprintf(
      date_text,
      sizeof(date_text),
      "%s %02u.%02u.20%02u",
      RTC_WeekDayName(date.WeekDay),
      (unsigned)date.Date,
      (unsigned)date.Month,
      (unsigned)date.Year);

  SSD1306_Clear();

  /*
   * HH:MM:SS великим шрифтом.
   * 8 символів × 6 колонок × scale 2 = 96 px.
   * (128 - 96) / 2 = 16.
   */
  SSD1306_DrawString(
      16,
      8,
      time_text,
      2);

  /*
   * EEE DD.MM.YYYY
   */
  SSD1306_DrawString(
      22,
      42,
      date_text,
      1);

  return SSD1306_Update();
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
