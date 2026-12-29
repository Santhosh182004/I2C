/*
Task 1: I²C Communication Between Two PIC16F877A Microcontrollers for LED Control
Aim:
To establish I²C communication between two PIC16F877A microcontrollers, where the master transmits commands to control an LED connected to the slave microcontroller.
*/

// I2C Master Program

#include <pic.h>                  

#define _XTAL_FREQ 20000000         

void i2c_init()
{
    TRISC3 = 1;                     // Configures RC3 (SCL) pin as input (required for MSSP I2C control)
    TRISC4 = 1;                     // Configures RC4 (SDA) pin as input (required for MSSP I2C control)

    SSPCON = 0x28;                  // 0010 1000: Bit 5 (SSPEN=1) enables MSSP module & serial pins; Bits 3-0 (1000) select I2C Master mode; WCOL=0 & SSPOV=0 (no collision/overflow)
    SSPCON2 = 0x00;                 // 0000 0000: Resets all I2C control/status bits (SEN=0, RSEN=0, PEN=0, RCEN=0, ACKEN=0, GCEN=0) to idle state (or) [Initializes I2C control bits with no operation in progress]
    SSPADD = 49;                    // Sets I2C clock speed to 100 kHz using formula: SSPADD = (Fosc / (4 * Fscl)) - 1 = (20MHz / (4 * 100kHz)) - 1 = 49

    SSPSTAT = 0x80;                 // 1000 0000: Bit 7 (SMP=1) disables slew rate control for 100 kHz standard speed; Bit 6 (CKE=0) selects standard I2C input thresholds
}

// Ensures the I2C bus is idle and no previous operation is in progress before starting a new one
void i2c_wait()
{
    while((SSPCON2 & 0x1F) || (SSPSTAT & 0x04)); // Waits while lower 5 bits of SSPCON2 (SEN, RSEN, PEN, RCEN, ACKEN) are active OR R/W bit (bit 2 of SSPSTAT) indicates transmit in progress
}

void i2c_start() 
{
    i2c_wait();                     // Waits until the previous MSSP operation is completed
    SEN = 1;                        // Initiates the I2C START condition (SDA goes HIGH to LOW while SCL is HIGH)
    while(SEN);                     // Waits until hardware completes the START condition and automatically clears SEN to 0
}

void i2c_stop()
{
    i2c_wait();                     // Waits until the previous I2C operation finishes
    PEN = 1;                        // Initiates the I2C STOP condition (SDA goes LOW to HIGH while SCL is HIGH)
    while(PEN);                     // Waits until hardware completes the STOP condition and automatically clears PEN to 0
}

void i2c_write(unsigned char data)
{
    i2c_wait();                     // Waits until the I2C bus is idle before loading new data
    SSPIF = 0;                      // Clears the MSSP interrupt flag before starting transmission
    SSPBUF = data;                  // Loads the 8-bit data/address byte into the buffer to begin transmission
    while(SSPIF == 0);              // Waits until all 8 bits are transmitted and the 9th ACK/NACK clock cycle completes (hardware sets SSPIF = 1)
    SSPIF = 0;                      // Clears the MSSP interrupt flag in software for the next operation
}

void main()
{
    i2c_init();                     // Initializes the PIC microcontroller in I2C Master mode

    while(1)                        // Infinite loop to continuously toggle the slave LED
    {
        // --- LED ON Sequence ---
        i2c_start();                // Sends START condition to begin I2C communication
        i2c_write(0x40);            // Sends 7-bit slave address (0x20) + Write bit (0) = 0x40
        i2c_write('1');             // Sends ASCII character '1' (0x31) as data to turn the slave LED ON
        i2c_stop();                 // Sends STOP condition to end the current I2C frame

        __delay_ms(2000);           // Keeps the LED in the ON state for 2 seconds (2000 ms)

        // --- LED OFF Sequence ---
        i2c_start();                // Sends START condition to begin a new I2C communication
        i2c_write(0x40);            // Sends 7-bit slave address (0x20) + Write bit (0) = 0x40
        i2c_write('0');             // Sends ASCII character '0' (0x30) as data to turn the slave LED OFF
        i2c_stop();                 // Sends STOP condition to end the current I2C frame

        __delay_ms(2000);           // Keeps the LED in the OFF state for 2 seconds (2000 ms)
    }
}