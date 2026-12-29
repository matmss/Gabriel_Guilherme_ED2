# Gabriel_Guilherme_ED2

An Arduino Uno sketch that simulates a conveyor belt cycle. Pressing the start button runs a timed sequence of outputs, then adds one to a count of pieces removed from the belt and prints it to the serial port.

By Gabriel Mendes and Guilherme Matheus. The circuit is on [Tinkercad](https://www.tinkercad.com/things/9P35mbB5jUz/editel).

## Pins

| Pin | Direction | Use |
|---|---|---|
| 6 | Input, pull-up | Start button (connects to GND) |
| 10 | Input, pull-up | Emergency button (connects to GND) |
| A0 | Analog input | Potentiometer, sets the motor speed |
| 11, 12, 13 | Output | Turned on one by one at the start of the cycle |
| 3, 5 | PWM output | Motors with variable speed, in the second half of the cycle |
| 4 | Output | On/off only, in the second half of the cycle |

Pins 3, 4 and 5 are control signals. Drive motors through a transistor or driver board, not directly from the pins.

## Cycle

| Time after start | Outputs on |
|---|---|
| 0 s | 13 |
| 1 s | 13, 12 |
| 2 s | 13, 12, 11 |
| 3 s | 13, 12, 11, 5, 3 |
| 4 s | 13, 12, 11, 3 |
| 5 s | 13, 12, 11, 3, 4 |
| 6 s | None. The piece is counted |

Each press runs one cycle, even if the button is held down. The count goes back to zero when the board resets.

## Motor speed

The potentiometer sets the PWM duty cycle on pins 3 and 5, from 0% to 100%. Turning it while the motors are running changes their speed right away. Pin 4 has no PWM on the Uno, so it is always either off or fully on.

At the lowest setting the motors on pins 3 and 5 don't turn, but the cycle still runs and the piece is still counted. Many motors also need more than a small duty cycle to start turning.

## Emergency button

Pressing the emergency button at any point turns every output off immediately and cancels the cycle, and the piece isn't counted. To start again, release the emergency button, then press the start button. If the start button was held down the whole time, release it first.

This is a software stop for a learning project. Real machinery needs a hardware emergency stop that cuts the power.

## Running it

1. Clone the repository and open `Gabriel_Guilherme_ED2.ino` in the Arduino IDE. No extra libraries are needed.
2. Select **Arduino Uno** and upload.
3. Open the Serial Monitor at **9600 baud** and press the start button.

With `arduino-cli`:

```bash
git clone https://github.com/matmss/Gabriel_Guilherme_ED2.git
arduino-cli core install arduino:avr
arduino-cli compile -b arduino:avr:uno Gabriel_Guilherme_ED2
```

## Testing

The compiled firmware was run in an ATmega328P simulator, covering the output sequence, the piece count, the motor speed at five potentiometer positions, a held start button, and the emergency button at every stage of the cycle. It has not been retested on a physical board.
