# I²C LED control with LCD feedback

[Repository index](../README.md)

Display the receiver’s LED state on an LM016L character LCD. The master sends the same commands as the LED-only exercise.

## Firmware and circuit

- **Tools** Legacy MPLAB IDE, HI-TECH PICC with `pic.h`, and Proteus 8.
- **Parts** Two PIC16F877As at 20 MHz, SCL and SDA pull-ups, a yellow LED and a 16×2 LM016L display.
- **Master** [i2c_lcd.c](i2c_lcd.c) builds as `lcd_led.hex`.
- **Receiver** [lcd_slave.c](lcd_slave.c) builds as `slave.hex`.
- **Editable circuit** [i2c_with_lcd_led_pic2.pdsprj](i2c_with_lcd_led_pic2.pdsprj)

| Signal | Connection |
| --- | --- |
| SCL | RC3 on both PICs, pulled up to the supply |
| SDA | RC4 on both PICs, pulled up to the supply |
| LED | Receiver RB0, high for ON |
| LCD RS, R/W, E | Receiver RC0, RC1, RC2 respectively |
| LCD D0–D7 | Receiver RD0–RD7 in 8-bit mode |

## How it works

The master selects I²C mode with `SSPCON = 0x28`. It waits for the MSSP to become idle, sets `SEN`, writes `0x40` and one command through `SSPBUF`, then sets `PEN`. It waits two seconds between commands. The receiver uses `SSPCON = 0x36` and `SSPADD = 0x40` for 7-bit address `0x20`.

The receiver checks `SSPIF` and `BF` before reading `SSPBUF`. It initializes the display to `LED OFF`. Receiving `'1'` sets RB0 and writes `LED ON ` at the start of the first row. The trailing space overwrites the final F from OFF. Receiving `'0'` clears RB0 and restores `LED OFF`.

## Reproducing the exercise

1. Create two PIC16F877A projects in MPLAB with HI-TECH PICC. Add only [i2c_lcd.c](i2c_lcd.c) to the master project and only [lcd_slave.c](lcd_slave.c) to the receiver project. Each source defines its own `main`.
2. Build both HEX files. Open the linked Proteus circuit and assign `lcd_led.hex` to the master and `slave.hex` to the receiver. Set both clocks to 20 MHz.
3. Run the simulation. Check the I²C debugger for alternating payloads `0x31` and `0x30` at address `0x20`. Compare each command with the state of RB0.

## Expected output

The LCD should alternate between **LED ON** and **LED OFF** with RB0. The LCD initializes before the receiver enables I²C, so the first write can arrive too early. Observe a full cycle after initialization. This description follows the firmware and schematic. A matching LCD simulation capture was unavailable.
