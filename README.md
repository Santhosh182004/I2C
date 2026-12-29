# I²C

Two PIC16F877A boards share a simulated I²C bus in Proteus. The first PIC sends one character every two seconds. The second PIC switches an LED and, in the second exercise, also writes the state to a 16×2 LCD.

| Task | Output | Evidence |
| --- | --- | --- |
| [i2c_with_led_pic2_slave](i2c_with_led_pic2_slave/README.md) | Yellow LED on RB0 | Two frames from the original simulation |
| [i2c_with_lcd_led_pic2](i2c_with_lcd_led_pic2/README.md) | RB0 LED and LCD status | Source and circuit review |

## Reading the bus

Both master programs send the same sequence. The 7-bit address is `0x20`. Shifting it left and setting the write bit to zero produces the address byte `0x40`. The next byte is an ASCII character.

| Transaction | Address byte | Payload | Intended action |
| --- | --- | --- | --- |
| START → write → STOP | `0x40` | `0x31` ('1') | Set RB0 |
| START → write → STOP | `0x40` | `0x30` ('0') | Clear RB0 |

At 20 MHz, the master setting `SSPADD = 49` gives a nominal clock of 20,000,000 / (4 × 50) = **100 kHz**. The receiver uses the same register for its address. Both programs use polling. The master waits for `SSPIF` and leaves `ACKSTAT` unchecked, so a completed transfer alone cannot confirm that the receiver acknowledged it.

[Embedded portfolio](https://github.com/Santhosh182004/Santhosh182004/blob/main/PORTFOLIO.md) · [UART exercises](https://github.com/Santhosh182004/UART)
