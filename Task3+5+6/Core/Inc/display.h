/*
 * display.h
 *
 *  Created on: 25 Nov 2026
 *      Author: oscar
 */

#ifndef INC_DISPLAY_H_
#define INC_DISPLAY_H_
#ifndef DISPLAY_H_
#define DISPLAY_H_
#include <stdint.h>

void Display_Init(void);
void Display_Update(float fd, float speed_mps);
void Display_PollButtons(uint32_t window_ms);

#endif


#endif /* INC_DISPLAY_H_ */
