/*
 * lcd.h
 *
 *  Created on: Oct 28, 2025
 *      Author: user
 */



#ifndef LCD_H_
#define LCD_H_

#include "reg_util.h"
#include "stm32f429xx.h"
#include "ili9341_reg.h"

#define LCD_HSW						10U
#define LCD_HBP						20U
#define LCD_HFP						10U

#define LCD_VSW						2U
#define LCD_VBP						4U
#define LCD_VFP						4U

#define PORTRAIT 					0
#define LANDSCAPE					1

#define LCD_ORIENTATION				PORTRAIT

#if (LCD_ORIENTATION == PORTRAIT)
	#define LCD_ACTIVE_WIDTH		240U
	#define LCD_ACTIVE_HEIGHT 		320U
#elif (LCD_ORIENTATION == LANDSCAPE)
	#define LCD_ACTIVE_WIDTH		320U
	#define LCD_ACTIVE_HEIGHT 		240U
#endif



#define LTDC_LAYER_WIDTH				LCD_ACTIVE_WIDTH
#define LTDC_LAYER_HEIGHT				LCD_ACTIVE_HEIGHT
#define LTDC_LAYER_H_START				0
#define LTDC_LAYER_H_STOP				LCD_ACTIVE_WIDTH
#define LTDC_LAYER_V_START				0
#define LTDC_LAYER_V_STOP				LCD_ACTIVE_HEIGHT

#define LCD_PIXEL_FORMAT_L8			1
#define LCD_PIXEL_FORMAT_BGR565		2
#define LCD_PIXEL_FORMAT_BGR666		3
#define LCD_PIXEL_FORMAT_BGR888		4

#define LCD_PIXEL_FORMAT			LCD_PIXEL_FORMAT_BGR565


extern GPIO_TypeDef *ltdc_io_ports[];
extern const uint8_t ltdc_pins[];
extern const uint8_t total_ltdc_pins;

void LCD_Init(void);
uint32_t lcd_get_fb_address(void);
void lcd_set_fb_background_color(uint32_t rgb888);
void show_rawen(void);
void LCD_Set_Orientation(int orientation);


#endif /* LCD_H_ */
