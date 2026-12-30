# IR Object Counter

An Arduino-based event counter that increments once when a digital sensor input becomes active. The project demonstrates edge-based event detection, input debouncing, and serial output.

## Simulation note

The project was demonstrated in Tinkercad. Because of simulator limitations for the IR sensor, a push button was used to represent the sensor's digital output. The simulation validates the input and counting logic; it does **not** establish physical IR sensor performance.

## Behavior

- Reads the sensor signal on digital pin D8.
- Uses `INPUT_PULLUP`; the active event is assumed to be a LOW signal.
- Applies a 30 ms stability interval to reject short input fluctuations.
- Increments the count once when the stable input changes to LOW.
- Prints the updated count to the Serial Monitor at 9600 baud.
- Turns the indicator LED on while the input is active.

## Pin map

| Signal | Arduino pin |
|---|---:|
| Sensor output / simulated button input | D8 |
| Indicator LED | D13 |

With `INPUT_PULLUP`, a push button used for simulation should connect the input pin to GND when pressed. For an IR module, confirm that its output polarity matches the active-LOW assumption.

## Run

1. Open `ir_object_counter.ino` in the Arduino IDE.
2. Select Arduino Uno and the correct port, or open the Tinkercad circuit.
3. Check the wiring and active-LOW input assumption.
4. Upload or start the simulation.
5. Open the Serial Monitor at **9600 baud** and trigger the input.

## Validation and scope

- **Environment:** Tinkercad simulation using a push button as the sensor signal.
- **Physical IR sensor validation:** not claimed by this repository.
- The counter is held in RAM and resets when the board restarts.

## Current limitations

- No EEPROM or other non-volatile count storage.
- No display beyond the Serial Monitor.
- No direction detection or object-spacing logic.
- Debounce timing may need adjustment for a specific sensor module.

## Possible next steps

- Verify signal polarity and timing with a physical IR module.
- Add an optional reset input.
- Add non-volatile storage with a documented write strategy.
- Add a display or structured serial output.
