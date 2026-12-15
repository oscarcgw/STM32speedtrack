/*
 * display.c
 *
 *  Created on: 25 Nov 2026
 *      Author: oscar
 */

#include "main.h"
#include "display.h"
#include "lcd16x2.h"
#include "processing.h"
#include <stdio.h>

extern ADC_HandleTypeDef hadc1;

typedef enum { BTN_NONE = 0, BTN_RIGHT, BTN_UP, BTN_DOWN, BTN_LEFT, BTN_SELECT } Button_t;

static const char *unit_names[] = { "m/s ", "km/h", "mph " };
#define UNIT_COUNT 3

static uint8_t browse_idx = 0, selected_unit = 0, in_unit_menu = 0;
static float   last_fd = 0.0f, last_speed = 0.0f;

static Button_t Read_Button(void)
{
    uint32_t v = 4095;
    Adc_SelectChannel(ADC_CHANNEL_5, ADC_SAMPLETIME_92CYCLES_5);   /* keypad on PA0 */
    HAL_ADC_Start(&hadc1);
    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK) v = HAL_ADC_GetValue(&hadc1);
    HAL_ADC_Stop(&hadc1);

    if (v > 3800) return BTN_NONE;
    if (v < 200)  return BTN_RIGHT;
    if (v < 1000) return BTN_UP;
    if (v < 1800) return BTN_DOWN;
    if (v < 2600) return BTN_LEFT;
    if (v < 3400) return BTN_SELECT;
    return BTN_NONE;
}

static void Draw_Screen(void)
{
    char line[32];

    if (!in_unit_menu) {
        float disp = last_speed;                         /* m/s */
        if (selected_unit == 1)      disp = last_speed * 3.6f;
        else if (selected_unit == 2) disp = last_speed * 2.23694f;

        LCD_SetCursor(0, 0);
        snprintf(line, sizeof(line), "fd:%7.1f Hz   ", last_fd);
        LCD_Print(line);

        LCD_SetCursor(1, 0);
        snprintf(line, sizeof(line), "v:%7.2f %s ", disp, unit_names[selected_unit]);
        LCD_Print(line);
    } else {
        LCD_SetCursor(0, 0);
        LCD_Print("Select Unit:    ");
        LCD_SetCursor(1, 0);
        snprintf(line, sizeof(line), "> %-14s", unit_names[browse_idx]);
        LCD_Print(line);
    }
}

void Display_Init(void)
{
    LCD_Init();
    Draw_Screen();
}

void Display_Update(float fd, float speed_mps)
{
    last_fd = fd;
    last_speed = speed_mps;
    if (!in_unit_menu) Draw_Screen();
}

/* Poll the keypad for window_ms, handling presses as they happen */
void Display_PollButtons(uint32_t window_ms)
{
    static Button_t last_btn = BTN_NONE;
    uint32_t start = HAL_GetTick();

    while ((HAL_GetTick() - start) < window_ms) {
        Button_t btn = Read_Button();

        if (btn != BTN_NONE && last_btn == BTN_NONE) {
            if (!in_unit_menu) {
                if (btn == BTN_SELECT) { browse_idx = selected_unit; in_unit_menu = 1; }
            } else {
                if (btn == BTN_UP)          browse_idx = (browse_idx == 0) ? UNIT_COUNT - 1 : browse_idx - 1;
                else if (btn == BTN_DOWN)   browse_idx = (browse_idx + 1) % UNIT_COUNT;
                else if (btn == BTN_SELECT) { selected_unit = browse_idx; in_unit_menu = 0; }
                else if (btn == BTN_LEFT)   in_unit_menu = 0;
            }
            Draw_Screen();
        }
        last_btn = btn;
        HAL_Delay(20);                                   /* also acts as debounce */
    }
}
