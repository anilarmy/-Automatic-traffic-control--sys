/*******************************************************************************
 * File: lcd.c
 * Description: 16x2 LCD Driver Implementation for 8051 Microcontroller
 * 
 * LCD Connections:
 * - P2: D0-D7 (Data lines) - Used to send data/commands to LCD
 * - P3.0: RS (Register Select) - Selects command mode (0) or data mode (1)
 * - P3.1: RW (Read/Write) - Set to 0 for writing to LCD
 * - P3.2: EN (Enable) - Pulse this pin to latch data into LCD
 ******************************************************************************/

// Include the 8051 register definitions
#include <reg51.h>

// Include our LCD header file (contains function declarations)
#include "lcd.h"

// Include delay functions (needed for timing)
#include "delay.h"

// LCD Control Pins Definition
// 'sbit' defines a single bit (one pin) from a port
sbit RS = P3^0;  // Register Select: 0=Command, 1=Data
sbit RW = P3^1;  // Read/Write: 0=Write, 1=Read (we only write, so always 0)
sbit EN = P3^2;  // Enable: Send a pulse (0→1→0) to latch data

// LCD Data Port
// '#define' creates a shortcut name
// Whenever we write LCD_DATA, it means Port 2
#define LCD_DATA P2

/*******************************************************************************
 * Function: lcd_cmd
 * Description: Send a COMMAND to the LCD
 * 
 * Commands are instructions like:
 *   - Clear screen
 *   - Move cursor
 *   - Turn display on/off
 * 
 * Parameter: cmd - The command byte to send
 ******************************************************************************/
void lcd_cmd(unsigned char cmd)
{
    // Step 1: Put the command byte on the data lines (Port 2)
    LCD_DATA = cmd;  // All 8 pins of Port 2 now have the command value
    
    // Step 2: Set RS to 0 (tells LCD: "This is a COMMAND, not data")
    RS = 0;
    
    // Step 3: Set RW to 0 (tells LCD: "We are WRITING to you")
    RW = 0;
    
    // Step 4: Create a pulse on Enable pin (this makes LCD read the command)
    EN = 1;  // Enable goes HIGH
    delay_us(10);  // Wait 10 microseconds (LCD needs time to see the HIGH signal)
    EN = 0;  // Enable goes LOW (falling edge latches the command into LCD)
    
    // Step 5: Wait for LCD to process the command
    delay_ms(5);  // 5 milliseconds delay (LCD needs time to execute command)
}

/*******************************************************************************
 * Function: lcd_data
 * Description: Send DATA to the LCD (a character to display)
 * 
 * Data is the actual character/number you want to show on screen.
 * Example: 'A', 'B', '1', '2', etc.
 * 
 * Parameter: dat - The data byte (character) to send
 ******************************************************************************/
void lcd_data(unsigned char dat)
{
    // Step 1: Put the data byte on the data lines (Port 2)
    LCD_DATA = dat;  // The character value is now on Port 2
    
    // Step 2: Set RS to 1 (tells LCD: "This is DATA, not a command")
    RS = 1;
    
    // Step 3: Set RW to 0 (tells LCD: "We are WRITING to you")
    RW = 0;
    
    // Step 4: Create a pulse on Enable pin
    EN = 1;  // Enable goes HIGH
    delay_us(10);  // Wait 10 microseconds
    EN = 0;  // Enable goes LOW (latches the data into LCD)
    
    // Step 5: Wait for LCD to process and display the character
    delay_ms(2);  // 2 milliseconds delay
}

/*******************************************************************************
 * Function: lcd_init
 * Description: Initialize the LCD in 8-bit mode, 2 lines, 5x7 font
 * 
 * This MUST be called once at the start, before using the LCD.
 * It sends specific commands to configure the LCD properly.
 ******************************************************************************/
void lcd_init(void)
{
    // Wait for LCD to power up completely
    delay_ms(20);  // 20ms delay (LCD needs time after power-on)
    
    // Command 1: 0x38 = Function Set
    // Binary: 0011 1000
    // Meaning: 8-bit mode, 2 lines, 5x7 character font
    lcd_cmd(0x38);
    
    // Command 2: 0x0C = Display Control
    // Binary: 0000 1100
    // Meaning: Display ON, Cursor OFF, Blink OFF
    lcd_cmd(0x0C);
    
    // Command 3: 0x06 = Entry Mode Set
    // Binary: 0000 0110
    // Meaning: Auto-increment cursor, No display shift
    lcd_cmd(0x06);
    
    // Command 4: 0x01 = Clear Display
    // Clears all text and moves cursor to home position
    lcd_cmd(0x01);
    delay_ms(2);  // Clear command needs extra time
    
    // Command 5: 0x80 = Set cursor to home position (top-left)
    lcd_cmd(0x80);
}

/*******************************************************************************
 * Function: lcd_print
 * Description: Print a STRING (text) on the LCD
 * 
 * A string is a sequence of characters ending with '\0'
 * Example: "Hello" is actually: 'H', 'e', 'l', 'l', 'o', '\0'
 * 
 * Parameter: str - Pointer to the string (array of characters)
 ******************************************************************************/
void lcd_print(unsigned char *str)
{
    // Declare a counter variable
    unsigned char i = 0;
    
    // Loop through each character in the string
    // '\0' is the null terminator (marks end of string)
    while(str[i] != '\0')
    {
        // Send the current character to LCD
        lcd_data(str[i]);
        
        // Move to next character
        i++;
        
        // Loop continues until we hit '\0'
    }
}

/*******************************************************************************
 * Function: lcd_clear
 * Description: Clear the entire LCD screen
 * 
 * This removes all text and moves cursor back to the start.
 ******************************************************************************/
void lcd_clear(void)
{
    // Send the "Clear Display" command (0x01)
    lcd_cmd(0x01);
    
    // Wait for clear operation to complete
    delay_ms(2);
}

/*******************************************************************************
 * Function: lcd_goto
 * Description: Move the cursor to a specific position on the LCD
 * 
 * The LCD has 2 rows (0 and 1) and 16 columns (0 to 15)
 * 
 * Parameters:
 *   - row: Which line (0 = first line, 1 = second line)
 *   - col: Which column (0 to 15)
 * 
 * Example: lcd_goto(1, 5) moves cursor to 2nd row, 6th column
 ******************************************************************************/
void lcd_goto(unsigned char row, unsigned char col)
{
    // Declare variable to hold the calculated position
    unsigned char position;
    
    // Calculate the position address based on row and column
    if(row == 0)
    {
        // First line (Row 0):
        // Position = 0x80 + column number
        // 0x80 is the base address for line 1
        position = 0x80 + col;
    }
    else
    {
        // Second line (Row 1):
        // Position = 0xC0 + column number
        // 0xC0 is the base address for line 2
        position = 0xC0 + col;
    }
    
    // Send the position command to move cursor
    lcd_cmd(position);
}
