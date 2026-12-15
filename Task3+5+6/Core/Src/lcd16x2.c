/*
 * lcd16x2.c
 *
 *  Created on: Nov 24, 2026
 *      Author: xeneth
 */
#include "lcd16x2.h"

static void LCD_EnablePulse(void)
{
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_SET);   // D9 (EN)
    HAL_Delay(1);
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_RESET);
    HAL_Delay(1);
}

static void LCD_Send4Bits(uint8_t nibble)
{
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5,  (nibble & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET); // D4
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4,  (nibble & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET); // D5
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, (nibble & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET); // D6
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8,  (nibble & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET); // D7
    LCD_EnablePulse();
}

static void LCD_SendByte(uint8_t val, uint8_t isData)
{
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, isData ? GPIO_PIN_SET : GPIO_PIN_RESET); // D8 (RS)
    LCD_Send4Bits(val >> 4);
    LCD_Send4Bits(val & 0x0F);
}

void LCD_Clear(void)
{
    LCD_SendByte(0x01, 0);
    HAL_Delay(2);
}

void LCD_SetCursor(uint8_t row, uint8_t col)
{
    uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    LCD_SendByte(addr, 0);
}

void LCD_Print(char *str)
{
    while (*str)
    {
        LCD_SendByte((uint8_t)(*str++), 1);
    }
}

void LCD_Init(void)
{
    HAL_Delay(50);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, GPIO_PIN_RESET); // RS = 0

    LCD_Send4Bits(0x03);
    HAL_Delay(5);
    LCD_Send4Bits(0x03);
    HAL_Delay(1);
    LCD_Send4Bits(0x03);
    HAL_Delay(1);
    LCD_Send4Bits(0x02); // Switch to 4-bit mode

    LCD_SendByte(0x28, 0); // 4-bit, 2 lines, 5x8 font
    LCD_SendByte(0x0C, 0); // Display ON, cursor OFF
    LCD_SendByte(0x06, 0); // Auto-increment cursor
    LCD_Clear();
}


