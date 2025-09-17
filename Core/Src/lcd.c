#include "lcd.h"
#include "main.h"

// Пины LCD (замените на ваши)
#define RS_PIN GPIO_PIN_0
#define RS_PORT GPIOB
#define E_PIN GPIO_PIN_1
#define E_PORT GPIOB
#define D4_PIN GPIO_PIN_4
#define D4_PORT GPIOB
#define D5_PIN GPIO_PIN_5
#define D5_PORT GPIOB
#define D6_PIN GPIO_PIN_6
#define D6_PORT GPIOB
#define D7_PIN GPIO_PIN_7
#define D7_PORT GPIOB

static void LCD_Enable(void) {
    HAL_GPIO_WritePin(E_PORT, E_PIN, GPIO_PIN_SET);
    HAL_Delay(1);
    HAL_GPIO_WritePin(E_PORT, E_PIN, GPIO_PIN_RESET);
    HAL_Delay(1);
}

void LCD_SendCommand(uint8_t cmd) {
    HAL_GPIO_WritePin(RS_PORT, RS_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(D4_PORT, D4_PIN, (cmd & 0x10) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(D5_PORT, D5_PIN, (cmd & 0x20) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(D6_PORT, D6_PIN, (cmd & 0x40) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(D7_PORT, D7_PIN, (cmd & 0x80) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    LCD_Enable();
    HAL_GPIO_WritePin(D4_PORT, D4_PIN, (cmd & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(D5_PORT, D5_PIN, (cmd & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(D6_PORT, D6_PIN, (cmd & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(D7_PORT, D7_PIN, (cmd & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    LCD_Enable();
}

void LCD_SendData(uint8_t data) {
    HAL_GPIO_WritePin(RS_PORT, RS_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(D4_PORT, D4_PIN, (data & 0x10) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(D5_PORT, D5_PIN, (data & 0x20) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(D6_PORT, D6_PIN, (data & 0x40) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(D7_PORT, D7_PIN, (data & 0x80) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    LCD_Enable();
    HAL_GPIO_WritePin(D4_PORT, D4_PIN, (data & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(D5_PORT, D5_PIN, (data & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(D6_PORT, D6_PIN, (data & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(D7_PORT, D7_PIN, (data & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    LCD_Enable();
}

void LCD_Init(void) {
    HAL_Delay(50);
    LCD_SendCommand(0x33);
    LCD_SendCommand(0x32);
    LCD_SendCommand(0x28); // 4-битный режим, 2 строки
    LCD_SendCommand(0x0C); // Включить дисплей, курсор выключен
    LCD_SendCommand(0x06); // Инкремент курсора
    LCD_SendCommand(0x01); // Очистить дисплей
    HAL_Delay(2);
}

void LCD_SendString(char *str) {
    while (*str) LCD_SendData(*str++);
}

void LCD_Clear(void) {
    LCD_SendCommand(0x01);
    HAL_Delay(2);
}

void LCD_SetCursor(uint8_t row, uint8_t col) {
    uint8_t address = (row == 0) ? 0x80 + col : 0xC0 + col;
    LCD_SendCommand(address);
}