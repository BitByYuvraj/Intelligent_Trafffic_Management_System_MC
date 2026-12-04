/*
 * lcd_i2c.c
 *
 *  Created on: 19-Nov-2026
 *      Author: junea
 */

#include "lcd_i2c.h"
#include <stdio.h>

extern I2C_HandleTypeDef hi2c1;

/* Default 7-bit address shifted left for HAL (0x27 << 1 = 0x4E, 0x3F << 1 = 0x7E) */
static uint8_t lcd_addr = (0x27 << 1);

/* PCF8574 -> HD44780 pin mapping */
#define LCD_BACKLIGHT   0x08
#define LCD_ENABLE      0x04
#define LCD_RW          0x02
#define LCD_RS          0x01

static void LCD_WriteNibble(uint8_t nibble, uint8_t rs)
{
    uint8_t data_u = (nibble & 0xF0) | LCD_BACKLIGHT | (rs ? LCD_RS : 0x00);
    uint8_t data_t[2];

    data_t[0] = data_u | LCD_ENABLE;   /* EN = 1 */
    data_t[1] = data_u;                /* EN = 0 */

    HAL_I2C_Master_Transmit(&hi2c1, lcd_addr, data_t, 2, 100);
}

static void LCD_SendCmd(uint8_t cmd)
{
    LCD_WriteNibble(cmd & 0xF0, 0);
    LCD_WriteNibble((cmd << 4) & 0xF0, 0);
}

static void LCD_SendData(uint8_t data)
{
    LCD_WriteNibble(data & 0xF0, 1);
    LCD_WriteNibble((data << 4) & 0xF0, 1);
}

void LCD_Init(void)
{
    /* Auto-detect PCF8574 (0x27) or PCF8574A (0x3F) */
    if (HAL_I2C_IsDeviceReady(&hi2c1, (0x27 << 1), 3, 50) == HAL_OK)
    {
        lcd_addr = (0x27 << 1);
    }
    else if (HAL_I2C_IsDeviceReady(&hi2c1, (0x3F << 1), 3, 50) == HAL_OK)
    {
        lcd_addr = (0x3F << 1);
    }
    else
    {
        printf("ERROR: I2C LCD not detected on PB8(SCL)/PB9(SDA)\r\n");
    }

    /* HD44780 4-bit initialization sequence */
    HAL_Delay(50);
    LCD_WriteNibble(0x30, 0);
    HAL_Delay(5);
    LCD_WriteNibble(0x30, 0);
    HAL_Delay(1);
    LCD_WriteNibble(0x30, 0);
    HAL_Delay(10);
    LCD_WriteNibble(0x20, 0);   /* Switch to 4-bit mode */
    HAL_Delay(10);

    LCD_SendCmd(0x28);          /* 4-bit mode, 2 lines, 5x8 font */
    HAL_Delay(1);
    LCD_SendCmd(0x08);          /* Display OFF */
    HAL_Delay(1);
    LCD_SendCmd(0x01);          /* Clear display */
    HAL_Delay(2);
    LCD_SendCmd(0x06);          /* Entry mode: increment cursor, no shift */
    HAL_Delay(1);
    LCD_SendCmd(0x0C);          /* Display ON, cursor OFF, blink OFF */
    HAL_Delay(1);
}

void LCD_Clear(void)
{
    LCD_SendCmd(0x01);
    HAL_Delay(2);
}

void LCD_SetCursor(uint8_t row, uint8_t column)
{
    uint8_t addr = (row == 0) ? (0x80 + column) : (0xC0 + column);
    LCD_SendCmd(addr);
}

void LCD_Print(const char *str)
{
    while (*str)
    {
        LCD_SendData((uint8_t)(*str++));
    }
}
