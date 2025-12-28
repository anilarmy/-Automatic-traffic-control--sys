/*******************************************************************************
 * File: delay.c
 * Description: Delay Functions Implementation for 8051 Microcontroller
 * 
 * These functions create time delays (pauses) in the program.
 * 
 * IMPORTANT: The timing is calibrated for an 11.0592 MHz crystal oscillator.
 * If you use a different crystal frequency, you'll need to adjust the loops.
 ******************************************************************************/

// Include the 8051 register definitions
#include <reg51.h>

// Include the delay header file
#include "delay.h"

/*******************************************************************************
 * Function: delay_us
 * Description: Create a delay in MICROSECONDS (1 microsecond = 0.000001 second)
 * 
 * This is used for very short delays.
 * Example: delay_us(10) creates a 10 microsecond delay
 * 
 * Parameter: us - Number of microseconds to delay
 ******************************************************************************/
void delay_us(unsigned int us)
{
    // Declare loop counter variable
    unsigned int i;
    
    // Loop 'us' times
    // Each iteration of this loop takes approximately 1 microsecond
    for(i = 0; i < us; i++)
    {
        // _nop_() = "No Operation" instruction
        // It does nothing except waste one instruction cycle
        // At 11.0592 MHz, one instruction cycle ≈ 1.085 microseconds
        
        _nop_();  // Wait for 1 instruction cycle
        _nop_();  // Wait for 1 more instruction cycle
        
        // The two _nop_() instructions together create approximately 1us delay
        // (This is calibrated for 11.0592 MHz crystal)
    }
    
    // After the loop ends, we've waited approximately 'us' microseconds
}

/*******************************************************************************
 * Function: delay_ms
 * Description: Create a delay in MILLISECONDS (1 millisecond = 0.001 second)
 * 
 * This is used for longer delays.
 * Example: delay_ms(1000) creates a 1 second delay (1000 milliseconds)
 * 
 * Parameter: ms - Number of milliseconds to delay
 ******************************************************************************/
void delay_ms(unsigned int ms)
{
    // Declare loop counter variables
    unsigned int i, j;
    
    // Outer loop: Runs 'ms' times (once for each millisecond)
    for(i = 0; i < ms; i++)
    {
        // Inner loop: This creates approximately 1 millisecond delay
        // The value 123 is calibrated for 11.0592 MHz crystal
        for(j = 0; j < 123; j++)
        {
            // Each _nop_() wastes one instruction cycle
            _nop_();  // No operation
            _nop_();  // No operation
            _nop_();  // No operation
            _nop_();  // No operation
            _nop_();  // No operation
            _nop_();  // No operation
            _nop_();  // No operation
            _nop_();  // No operation
            
            // These 8 _nop_() instructions together with the loop overhead
            // create the right timing for 1ms when repeated 123 times
        }
        // After inner loop completes, approximately 1 millisecond has passed
    }
    
    // After outer loop completes, we've waited approximately 'ms' milliseconds
}

/*******************************************************************************
 * TIMING EXPLANATION (For Beginners):
 * 
 * 1. Crystal Frequency: 11.0592 MHz
 *    - This means the crystal oscillates 11,059,200 times per second
 * 
 * 2. Machine Cycle: 
 *    - 8051 takes 12 clock cycles to complete one machine cycle
 *    - So: 11,059,200 ÷ 12 = 921,600 machine cycles per second
 * 
 * 3. Time per Machine Cycle:
 *    - 1 ÷ 921,600 = 1.085 microseconds
 * 
 * 4. The _nop_() instruction takes 1 machine cycle (1.085 µs)
 * 
 * 5. By counting the number of _nop_() instructions and loops,
 *    we can create precise delays.
 * 
 * NOTE: If you change your crystal frequency, you need to recalculate
 * the loop counts to maintain accurate timing!
 ******************************************************************************/
