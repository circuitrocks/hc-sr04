# HC-SR04 — ultrasonic distance sensor

Sample sketch for the **[HC-SR04 Ultrasonic Distance Sensor](https://circuit.rocks/products/ultrasonic-ranging-sensor-hc-sr04-and-bracket-for-distance-sensors-in)**, sold by [Circuitrocks](https://circuit.rocks/).

This example measures distance using built-in Arduino functions only — **no external library required**.

## What you need

- 1x HC-SR04 module
- 1x Arduino Uno (or compatible 5V board)
- 4x jumper wires

## Wiring

| HC-SR04 pin | Arduino Uno pin |
|-------------|-----------------|
| VCC         | 5V              |
| GND         | GND             |
| TRIG        | D9              |
| ECHO        | D10             |

> **3.3 V boards (ESP32, Pi Pico, etc.):** the HC-SR04 is a 5 V module — its ECHO pin outputs 5 V logic, which can damage 3.3 V GPIO over time. Use a voltage divider on ECHO (1 kΩ in series + 2 kΩ to GND) or a level shifter. TRIG is fine to drive directly from 3.3 V.

## How to use

1. Open `hc-sr04.ino` in the Arduino IDE.
2. Select **Tools → Board → Arduino Uno** and the correct COM port.
3. Click **Upload**.
4. Open **Tools → Serial Monitor**, baud rate **9600**.
5. Move your hand toward and away from the sensor — the distance updates every 100 ms.

## How it works

1. The sketch sends a 10 µs HIGH pulse to TRIG.
2. The sensor emits an 8-cycle 40 kHz ultrasonic burst.
3. ECHO goes HIGH while waiting for the return, and LOW the moment the echo arrives.
4. `pulseIn(ECHO, HIGH)` measures how long ECHO stayed HIGH — the round-trip time.
5. Distance = duration × 0.0343 cm/µs ÷ 2 (for the round trip).

## Range and accuracy

- **Range**: ~2 cm to ~400 cm (the product page claims up to 500 cm; longer ranges work but get less reliable).
- **Resolution**: ~0.3 cm.
- **Beam angle**: <15° — the sensor can miss small or off-axis objects.

## Troubleshooting

- **Always reads 0 / "Out of range"** — check that TRIG and ECHO aren't swapped (the silkscreen labels are tiny and easy to miss).
- **Erratic values** — if there's no flat surface within the cone, you'll see jumps. Try pointing it at a wall first.
- **Fast jitter** — average a few readings, or use a median filter. Some jitter is normal for ultrasonic sensors.
- **Reads stuck near 38 cm** — that's the timeout firing on cycles where the echo never returns. Make sure the sensor isn't pointing at sound-absorbing material like foam.

## Datasheet

[HC-SR04 datasheet (SparkFun, PDF)](https://cdn.sparkfun.com/datasheets/Sensors/Proximity/HCSR04.pdf)

## License

This sample code is released under the MIT License — see [LICENSE](LICENSE).

## Got stuck?

Drop by [circuit.rocks](https://circuit.rocks/) — happy to help our customers get their modules working.
