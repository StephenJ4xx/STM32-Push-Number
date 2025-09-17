#ifndef PUSHNUMBER_LCD_H
#define PUSHNUMBER_LCD_H
#include "stm32f4xx_hal.h"

void LCD_Init(void);
void LCD_SendCommand(uint8_t cmd);
void LCD_SendData(uint8_t data);
void LCD_SendString(char *str);
void LCD_Clear(void);
void LCD_SetCursor(uint8_t row, uint8_t col);

#endif //PUSHNUMBER_LCD_H