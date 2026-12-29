# PIC-to-PIC LED control over I²C

[Repository index](../README.md)

Use a one-byte command from one PIC16F877A to switch a yellow LED connected to a second PIC16F877A.

## Firmware and circuit

- **Tools** Legacy MPLAB IDE, HI-TECH PICC with `pic.h`, and Proteus 8.
- **Parts** Two PIC16F877As at 20 MHz, SCL and SDA pull-ups, a yellow LED.
- **Master** [master_led.c](master_led.c) builds as `master_led_i2c.hex`.
- **Receiver** [slave_led.c](slave_led.c) builds as `slave_led_i2c.hex`.
- **Editable circuit** [i2c_with_led_pic2_slave.pdsprj](i2c_with_led_pic2_slave.pdsprj)

| Signal | Connection |
| --- | --- |
| SCL | RC3 on both PICs, pulled up to the supply |
| SDA | RC4 on both PICs, pulled up to the supply |
| LED | Receiver RB0, high for ON |

## How it works

The master selects I²C mode with `SSPCON = 0x28`. It waits for the MSSP to become idle, sets `SEN`, writes `0x40` and one command through `SSPBUF`, then sets `PEN`. It waits two seconds between commands. The receiver uses `SSPCON = 0x36` and `SSPADD = 0x40` for 7-bit address `0x20`.

The receiver polls `SSPIF` and reads `SSPBUF`. The address byte matches neither command. ASCII `'1'` sets RB0 and `'0'` clears it. The firmware compares character values, so sending binary 1 or 0 would skip both branches.

## Reproducing the exercise

1. Create two PIC16F877A projects in MPLAB with HI-TECH PICC. Add only [master_led.c](master_led.c) to the master project and only [slave_led.c](slave_led.c) to the receiver project. Each source defines its own `main`.
2. Build both HEX files. Open the linked Proteus circuit and assign `master_led_i2c.hex` to the master and `slave_led_i2c.hex` to the receiver. Set both clocks to 20 MHz.
3. Run the simulation. Check the I²C debugger for alternating payloads `0x31` and `0x30` at address `0x20`. Compare each command with the state of RB0.

## Recorded simulation output

| LED on | LED off |
| --- | --- |
| ![Yellow LED illuminated at 1 second](led-on.jpg) | ![Yellow LED dark at 4 seconds](led-off.jpg) |

Frames at 1 s and 4 s from my December 11 Proteus recording. The two states are visible in simulation. The two-second interval comes from the source code.
