/*******************************************************************************
 * File: lcd.h
 * Description: 16x2 LCD Driver Header for 8051 Microcontroller
 * Interface: 8-bit mode
 ******************************************************************************/

#ifndef LCD_H
#define LCD_H

// Function Prototypes
void lcd_init(void);
void lcd_cmd(unsigned char cmd);
void lcd_data(unsigned char dat);
void lcd_print(unsigned char *str);
void lcd_clear(void);
void lcd_goto(unsigned char row, unsigned char col);

#endif
