// I2C Slave Side Program with LED and LCD

#include <pic.h>                    

#define _XTAL_FREQ 20000000        

#define LED RB0                     // Maps LED macro to RB0 pin

// Macros mapping for LCD control pins
#define rs RC0                      // Maps LCD Register Select (RS) to RC0
#define rw RC1                      // Maps LCD Read/Write (RW) to RC1
#define en RC2                      // Maps LCD Enable (EN) to RC2

// Function declarations (prototypes)
   void lcd_init();                    // Initializes the LCD module
void cmd(unsigned char a);          // Sends a command byte to the LCD
void dat(unsigned char b);          // Sends a character data byte to the LCD
void show(const char *str);         // Prints a null-terminated string onto the LCD
void i2c_init();                    // Initializes MSSP module in 7-bit I2C Slave mode


// LCD Initialisation function
void lcd_init()
{
    __delay_ms(20);                 // Waits 20 ms after power-up for LCD internal initialization

    cmd(0x38);                      // Function set: 8-bit interface, 2 lines, 5x7 font matrix
    cmd(0x0E);                      // Display ON, cursor ON, cursor blink OFF
    cmd(0x01);                      // Clears the LCD display and returns cursor to home position
    cmd(0x06);                      // Entry mode set: increments cursor automatically after each character
    cmd(0x0C);                      // Display ON, cursor OFF, blink OFF (clean display mode)
    cmd(0x80);                      // Sets DDRAM address to line 1, column 0 (start of first line)
}
   

// LCD Command function
void cmd(unsigned char a)
{
    PORTD = a;                      // Places the 8-bit LCD command onto PORTD (D0-D7)

    rs = 0;                         // Selects LCD Command register (RS = 0)
    rw = 0;                         // Selects Write operation (RW = 0)

    en = 1;                         // Sets Enable HIGH to prepare LCD for latching command
    __delay_ms(2);                  // Holds EN HIGH for 2 ms to meet pulse width timing
    en = 0;                         // Falling edge (HIGH to LOW) latches the command into LCD
    __delay_ms(2);                  // Waits 2 ms for LCD to finish processing the command
}


// LCD Data function
void dat(unsigned char b)
{
    PORTD = b;                      // Places the 8-bit ASCII character onto PORTD (D0-D7)

    rs = 1;                         // Selects LCD Data register (RS = 1)
    rw = 0;                         // Selects Write operation (RW = 0)

    en = 1;                         // Sets Enable HIGH to prepare LCD for latching character
    __delay_ms(2);                  // Holds EN HIGH for 2 ms to meet pulse width timing
    en = 0;                         // Falling edge (HIGH to LOW) latches the character into LCD
    __delay_ms(2);                  // Waits 2 ms for LCD to finish writing the character
}


// LCD String print function
void show(const char *str)
{
    while(*str != '\0')             // Loops until reaching the null terminator '\0' at end of string
    {
        dat(*str);                  // Sends current character pointed to by str to LCD
        str++;                      // Advances pointer to the next character in the string
    }
}


// I2C Slave Initialisation
void i2c_init()
{
    TRISC3 = 1;                     // Configures RC3 (SCL) as input (clock driven by I2C master)
    TRISC4 = 1;                     // Configures RC4 (SDA) as input (MSSP controls data/ACK lines)

    SSPSTAT = 0x80;                 // 1000 0000: SMP=1 (100 kHz standard speed), CKE=0 (standard I2C level threshold characteristics)
    SSPCON = 0x36;                  // 0011 0110: SSPEN=1 (enable MSSP), CKP=1 (release clock stretch), 0110 (7-bit I2C Slave mode)
    SSPADD = 0x40;                  // Sets slave address register to 0x40 (matches master's 0x40 write address frame)

    SSPIF = 0;                      // Clears MSSP interrupt flag before starting communication
}


// Main function
void main()
{
    unsigned char data;             // Stores each byte read from SSPBUF

    TRISB0 = 0;                     // Configures RB0 as output for the status LED

    TRISD = 0x00;                   // Configures all PORTD pins (RD0-RD7) as outputs for LCD data lines

    TRISC0 = 0;                     // Configures RC0 (RS) as output
    TRISC1 = 0;                     // Configures RC1 (RW) as output
    TRISC2 = 0;                     // Configures RC2 (EN) as output

    LED = 0;                        // Turns LED OFF initially
    en = 0;                         // Ensures LCD Enable pin starts LOW

    lcd_init();                     // Initializes the LCD screen

    cmd(0x80);                      // Moves LCD cursor to start of line 1
    show("LED OFF");                // Displays initial status "LED OFF" on the LCD

    i2c_init();                     // Initializes MSSP module in 7-bit I2C Slave mode

    while(1)                        // Infinite loop to continuously monitor I2C bus activity
    {
        if(SSPIF == 1)              // Checks if MSSP interrupt flag is set (address match or data byte received)
        {
            if(BF == 1)             // Checks Buffer Full flag to verify a new byte is sitting in SSPBUF
            {
                data = SSPBUF;      // Reads byte from SSPBUF (also clears BF flag)
                SSPIF = 0;          // Clears SSPIF early so LCD delays do not mask a subsequent event

                if(data == '1')     // Checks if received byte is ASCII '1' (0x31)
                {
                    LED = 1;        // Turns LED ON

                    cmd(0x80);      // Moves LCD cursor to start of line 1
                    show("LED ON "); // Updates LCD to "LED ON " (extra space clears leftover 'F' from "LED OFF")
                }

                if(data == '0')     // Checks if received byte is ASCII '0' (0x30)
                {
                    LED = 0;        // Turns LED OFF

                    cmd(0x80);      // Moves LCD cursor to start of line 1
                    show("LED OFF");// Updates LCD to "LED OFF"
                }
            }
            else                    // Handles cases where SSPIF is set without BF being set
            {
                SSPIF = 0;          // Clears SSPIF to avoid getting stuck in the interrupt check
            }
        }
    }
}