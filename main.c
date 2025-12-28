/*******************************************************************************
 * File: main.c
 * Description: Automatic Traffic Light Control System for 8051 Microcontroller
 * Author: Embedded Systems Project
 * Date: 2025-12-28
 * 
 * Hardware Configuration:
 * - P1.0 to P1.2: North-South Traffic Lights (Red, Yellow, Green)
 * - P1.3 to P1.5: East-West Traffic Lights (Red, Yellow, Green)
 * - P2: LCD Data Port
 * - P3.0: LCD RS (Register Select)
 * - P3.1: LCD RW (Read/Write)
 * - P3.2: LCD EN (Enable)
 ******************************************************************************/

// Include the 8051 register definitions (this gives us access to ports like P1, P2, P3)
#include <reg51.h>

// Include our custom delay functions (for creating time delays)
#include "delay.h"

// Include our custom LCD functions (for displaying text on LCD)
#include "lcd.h"

// Traffic Light Pin Definitions - North-South Direction
// 'sbit' means single bit - we're defining individual pins
// P1^0 means Port 1, Bit 0 (the first pin of Port 1)
sbit NS_RED    = P1^0;  // Pin P1.0 controls North-South Red LED
sbit NS_YELLOW = P1^1;  // Pin P1.1 controls North-South Yellow LED
sbit NS_GREEN  = P1^2;  // Pin P1.2 controls North-South Green LED

// Traffic Light Pin Definitions - East-West Direction
sbit EW_RED    = P1^3;  // Pin P1.3 controls East-West Red LED
sbit EW_YELLOW = P1^4;  // Pin P1.4 controls East-West Yellow LED
sbit EW_GREEN  = P1^5;  // Pin P1.5 controls East-West Green LED

// Timing Definitions (in seconds)
// '#define' creates a constant that won't change during program execution
#define GREEN_TIME  60   // How long green light stays on (60 seconds)
#define YELLOW_TIME 5    // How long yellow light stays on (5 seconds)
#define ALL_RED_TIME 3   // Safety time when all lights are red (3 seconds)

// Function Prototypes (telling the compiler these functions exist)
// 'void' means the function doesn't return any value
void init_system(void);  // Initialize the whole system
void all_lights_off(void);  // Turn off all traffic lights
void north_south_green(void);  // Make North-South green
void north_south_yellow(void);  // Make North-South yellow
void east_west_green(void);  // Make East-West green
void east_west_yellow(void);  // Make East-West yellow
void display_status(unsigned char *direction, unsigned char *color, unsigned int time);  // Show status on LCD
void countdown_timer(unsigned int seconds);  // Show countdown on LCD

/*******************************************************************************
 * Function: main
 * Description: This is where the program starts executing
 ******************************************************************************/
void main(void)
{
    // Step 1: Initialize the system (setup LCD, ports, etc.)
    init_system();
    
    // Step 2: Display welcome message on LCD
    lcd_clear();  // Clear any previous text on LCD
    lcd_print("Traffic Control");  // Print text on first line of LCD
    lcd_goto(1, 0);  // Move cursor to second line, first position (row 1, column 0)
    lcd_print("System Ready!");  // Print text on second line
    delay_ms(2000);  // Wait for 2 seconds (2000 milliseconds) so user can read the message
    
    // Step 3: Main traffic control loop
    // 'while(1)' creates an infinite loop - this will run forever
    while(1)
    {
        // ========== PHASE 1: North-South gets Green Light ==========
        
        // Turn on: North-South Green, East-West Red
        north_south_green();
        
        // Display the current status on LCD
        // "N-S: GREEN  " means North-South is Green
        // "E-W: RED    " means East-West is Red
        display_status("N-S: GREEN  ", "E-W: RED    ", GREEN_TIME);
        
        // Start countdown timer for 60 seconds
        countdown_timer(GREEN_TIME);
        
        
        // ========== PHASE 2: North-South gets Yellow Warning ==========
        
        // Turn on: North-South Yellow, East-West Red
        north_south_yellow();
        
        // Display the current status
        display_status("N-S: YELLOW ", "E-W: RED    ", YELLOW_TIME);
        
        // Start countdown timer for 5 seconds
        countdown_timer(YELLOW_TIME);
        
        
        // ========== PHASE 3: All Red for Safety Clearance ==========
        
        // Turn off all lights first
        all_lights_off();
        
        // Turn on both red lights
        NS_RED = 1;  // 1 means ON (turn on North-South Red LED)
        EW_RED = 1;  // 1 means ON (turn on East-West Red LED)
        
        // Display the current status
        display_status("ALL RED     ", "CLEARING... ", ALL_RED_TIME);
        
        // Wait for 3 seconds (safety clearance time)
        countdown_timer(ALL_RED_TIME);
        
        
        // ========== PHASE 4: East-West gets Green Light ==========
        
        // Turn on: East-West Green, North-South Red
        east_west_green();
        
        // Display the current status
        display_status("N-S: RED    ", "E-W: GREEN  ", GREEN_TIME);
        
        // Start countdown timer for 60 seconds
        countdown_timer(GREEN_TIME);
        
        
        // ========== PHASE 5: East-West gets Yellow Warning ==========
        
        // Turn on: East-West Yellow, North-South Red
        east_west_yellow();
        
        // Display the current status
        display_status("N-S: RED    ", "E-W: YELLOW ", YELLOW_TIME);
        
        // Start countdown timer for 5 seconds
        countdown_timer(YELLOW_TIME);
        
        
        // ========== PHASE 6: All Red for Safety Clearance ==========
        
        // Turn off all lights first
        all_lights_off();
        
        // Turn on both red lights
        NS_RED = 1;  // Turn on North-South Red
        EW_RED = 1;  // Turn on East-West Red
        
        // Display the current status
        display_status("ALL RED     ", "CLEARING... ", ALL_RED_TIME);
        
        // Wait for 3 seconds
        countdown_timer(ALL_RED_TIME);
        
        // Now the loop repeats - goes back to Phase 1!
    }
}

/*******************************************************************************
 * Function: init_system
 * Description: Initialize the ports and LCD display
 ******************************************************************************/
void init_system(void)
{
    // Set Port 1 to 0x00 (all pins LOW/OFF)
    // This configures Port 1 as output for traffic lights
    P1 = 0x00;
    
    // Initialize the LCD display (setup LCD for use)
    lcd_init();
    
    // Turn off all traffic lights at startup
    all_lights_off();
}

/*******************************************************************************
 * Function: all_lights_off
 * Description: Turn OFF all traffic lights
 ******************************************************************************/
void all_lights_off(void)
{
    // Set each pin to 0 (which means OFF for the LED)
    NS_RED = 0;     // Turn OFF North-South Red LED
    NS_YELLOW = 0;  // Turn OFF North-South Yellow LED
    NS_GREEN = 0;   // Turn OFF North-South Green LED
    EW_RED = 0;     // Turn OFF East-West Red LED
    EW_YELLOW = 0;  // Turn OFF East-West Yellow LED
    EW_GREEN = 0;   // Turn OFF East-West Green LED
}

/*******************************************************************************
 * Function: north_south_green
 * Description: Set North-South to Green light, East-West to Red light
 ******************************************************************************/
void north_south_green(void)
{
    // First, turn off all lights (clean slate)
    all_lights_off();
    
    // Turn ON North-South Green light (1 means ON)
    NS_GREEN = 1;
    
    // Turn ON East-West Red light
    EW_RED = 1;
}

/*******************************************************************************
 * Function: north_south_yellow
 * Description: Set North-South to Yellow light, East-West to Red light
 ******************************************************************************/
void north_south_yellow(void)
{
    // First, turn off all lights
    all_lights_off();
    
    // Turn ON North-South Yellow light
    NS_YELLOW = 1;
    
    // Turn ON East-West Red light
    EW_RED = 1;
}

/*******************************************************************************
 * Function: east_west_green
 * Description: Set East-West to Green light, North-South to Red light
 ******************************************************************************/
void east_west_green(void)
{
    // First, turn off all lights
    all_lights_off();
    
    // Turn ON East-West Green light
    EW_GREEN = 1;
    
    // Turn ON North-South Red light
    NS_RED = 1;
}

/*******************************************************************************
 * Function: east_west_yellow
 * Description: Set East-West to Yellow light, North-South to Red light
 ******************************************************************************/
void east_west_yellow(void)
{
    // First, turn off all lights
    all_lights_off();
    
    // Turn ON East-West Yellow light
    EW_YELLOW = 1;
    
    // Turn ON North-South Red light
    NS_RED = 1;
}

/*******************************************************************************
 * Function: display_status
 * Description: Display the current traffic light status on LCD
 * Parameters: 
 *   - direction: Text for line 1 (e.g., "N-S: GREEN  ")
 *   - color: Text for line 2 (e.g., "E-W: RED    ")
 *   - time: Not used in this function (reserved for future use)
 ******************************************************************************/
void display_status(unsigned char *direction, unsigned char *color, unsigned int time)
{
    // Clear the LCD screen (remove old text)
    lcd_clear();
    
    // Print the direction status on first line
    // 'direction' is a pointer to a string (array of characters)
    lcd_print(direction);
    
    // Move cursor to second line, first column (row 1, column 0)
    lcd_goto(1, 0);
    
    // Print the color status on second line
    lcd_print(color);
}

/*******************************************************************************
 * Function: countdown_timer
 * Description: Show countdown timer on LCD (counts from 'seconds' down to 1)
 * Parameters:
 *   - seconds: Number of seconds to count down from
 ******************************************************************************/
void countdown_timer(unsigned int seconds)
{
    // Declare variables
    unsigned int i;  // Loop counter variable
    unsigned char time_str[5];  // Array to hold the time string (e.g., "60s ")
    
    // Loop from 'seconds' down to 1
    // Example: if seconds=60, loop runs: i=60, i=59, i=58, ... i=2, i=1
    for(i = seconds; i > 0; i--)
    {
        // Convert the number to a string so we can display it
        
        // Get the tens digit: if i=42, then 42/10 = 4
        time_str[0] = (i / 10) + '0';  // Adding '0' converts number to character
        
        // Get the ones digit: if i=42, then 42%10 = 2
        time_str[1] = (i % 10) + '0';  // % is modulo (remainder) operator
        
        // Add 's' to show it's seconds
        time_str[2] = 's';
        
        // Add a space for formatting
        time_str[3] = ' ';
        
        // End the string with null terminator (required for C strings)
        time_str[4] = '\0';
        
        // Move cursor to second line, 12th column (far right)
        lcd_goto(1, 12);
        
        // Display the countdown timer on LCD
        // Example: "60s ", "59s ", "58s ", etc.
        lcd_print(time_str);
        
        // Wait for 1 second (1000 milliseconds)
        delay_ms(1000);
        
        // Loop continues - i decreases by 1 each time
    }
    // When loop ends, timer has counted down to 0
}
