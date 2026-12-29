# Gabriel_Guilherme_ED2

An Arduino Uno sketch that simulates a conveyor belt cycle. Pressing the start button runs a timed sequence of outputs, then adds one to a count of pieces removed from the belt and prints it to the serial port.

By Gabriel Mendes and Guilherme Matheus. The circuit is on [Tinkercad](https://www.tinkercad.com/things/9P35mbB5jUz/editel).

## Pins

| Pin | Direction | Use |
|---|---|---|
| 6 | Input, pull-up | Start button (connects to GND) |
| 10 | Input, pull-up | Emergency button (connects to GND) |
| A0 | Analog input | Potentiometer |
| 11, 12, 13 | Output | Turned on one by one at the start of the cycle |
| 3, 4, 5 | Output | Turned on and off in the second half of the cycle |

Pins 3, 4 and 5 are logic signals. Drive motors through a transistor or driver board, not directly from the pins.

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

## Known limitations

- **The emergency button does not stop a running cycle.** The cycle uses `delay()`, so the button is only read between cycles. While pressed, it does block new cycles from starting. Don't rely on it as a safety stop.
- The potentiometer value is read and converted to a speed, but the speed isn't applied to any output.

## Testing

The compiled firmware was run in an ATmega328P simulator, covering the output sequence, the piece count, a held start button and the emergency button. It has not been retested on a physical board.
