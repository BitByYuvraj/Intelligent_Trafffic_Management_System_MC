/*
 * lcd_i2c.h
 *
 *  Created on: 19-Nov-2026
 *      Author: junea
 */

#ifndef INC_LCD_I2C_H_
#define INC_LCD_I2C_H_

#include "main.h"

void LCD_Init(void);
void LCD_Clear(void);
void LCD_SetCursor(uint8_t row, uint8_t column);
void LCD_Print(const char *str);

#endif /* INC_LCD_I2C_H_ */
