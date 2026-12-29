/* Task 1: I²C Communication Between Two PIC16F877A Microcontrollers for LED Control
Aim: 
To establish I²C communication between two PIC16F877A microcontrollers, where the master transmits commands to control an LED connected to the slave microcontroller.
*/

// I2C Slave Side Program

#include <pic.h>                    

#define _XTAL_FREQ 20000000         

#define LED RB0                     // Maps LED macro to pin RB0

void i2c_init()
{
    TRISC3 = 1;                     // Configures RC3 (SCL) pin as input (controlled by master clock)
    TRISC4 = 1;                     // Configures RC4 (SDA) pin as input (MSSP manages data/ACK lines)

    SSPSTAT = 0x80;                 // 1000 0000: Bit 7 (SMP=1) disables slew rate control for 100 kHz standard mode; Bit 6 (CKE=0) selects standard I2C input thresholds
    SSPCON = 0x36;                  // 0011 0110: Bit 5 (SSPEN=1) enables MSSP & serial pins; Bit 4 (CKP=1) releases SCL clock stretch; Bits 3-0 (0110) select 7-bit I2C Slave mode
    SSPADD = 0x40;                  // Sets this slave's address register value to 0x40 (matching master's 0x40 address byte)
}

void main()
{
    unsigned char data;             // Variable to hold each byte received from SSPBUF

    TRISB0 = 0;                     // Configures RB0 pin as digital output for the LED

    LED = 0;                        // Initializes LED state to OFF at startup

    i2c_init();                     // Initializes MSSP module in 7-bit I2C Slave mode

    while(1)                        // Infinite loop to continuously listen for I2C events
    {
        if(SSPIF == 1)              // Checks if an MSSP interrupt occurred (address match or data byte received)
        {
            data = SSPBUF;          // Reads received byte from SSPBUF (also clears BF flag; note: address byte is also read here before data byte)

            if(data == '1')         // Checks if received byte matches ASCII character '1' (0x31)
            {
                LED = 1;            // Turns the LED ON
            }

            if(data == '0')         // Checks if received byte matches ASCII character '0' (0x30)
            {
                LED = 0;            // Turns the LED OFF
            }

            SSPIF = 0;              // Clears MSSP interrupt flag in software for the next I2C event
        }
    }
}