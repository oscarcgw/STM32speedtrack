/*
 * lcd16x2.h
 *
 *  Created on: Nov 24, 2026
 *      Author: xeneth
 */

#ifndef LCD16X2_H_
#define LCD16X2_H_

#include "main.h"

void LCD_Init(void);
void LCD_Clear(void);
void LCD_SetCursor(uint8_t row, uint8_t col);
void LCD_Print(char *str);

#endif /*LCD16X2_H_ */
