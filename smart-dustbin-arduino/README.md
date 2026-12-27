# Smart Dustbin with Arduino

A beginner friendly touchless dustbin prototype. An Arduino Uno reads an HC-SR04 ultrasonic sensor and moves a servo to open the lid when a hand approaches.

## How it works

The sensor measures the distance to an object. A valid reading within 30 cm opens the lid. The lid closes after three seconds without another detection. The sketch samples periodically and limits the time spent waiting for an echo.

## Components

| Component | Quantity |
| --- | --- |
| Arduino Uno | 1 |
| HC-SR04 ultrasonic sensor | 1 |
| SG90 or similar servo | 1 |
| Dustbin with hinged lid | 1 |
| Jumper wires and suitable 5 V servo supply | As needed |

## Wiring

| Device pin | Connection |
| --- | --- |
| HC-SR04 VCC | Arduino 5V |
| HC-SR04 GND | Arduino GND |
| HC-SR04 TRIG | Arduino D2 |
| HC-SR04 ECHO | Arduino D3 |
| Servo signal | Arduino D9 |
| Servo power | Regulated 5 V supply |
| Servo ground | Supply GND and Arduino GND |

Use a supply rated for the servo's current draw. Connect the supply ground to Arduino ground. Do not connect a higher voltage supply directly to the servo. Check the servo's specifications and keep the mechanism clear while powering it on.

## Upload and use

1. Open `smart_dustbin/smart_dustbin.ino` in Arduino IDE.
2. Select Arduino Uno and the connected port under **Tools**.
3. Upload the sketch and open Serial Monitor at 9600 baud.
4. Bring a hand near the sensor and observe the lid. Remove your hand to let it close.

Adjust `DETECTION_CM`, `HOLD_OPEN_MS`, and the two servo angles near the top of the sketch to fit your build. Start with the servo arm detached and check the angles before connecting the lid.

## Troubleshooting

- If the lid does not move, check the servo supply, common ground and signal pin.
- If readings show no echo, check the sensor wiring and whether the target is within range.
- If the lid binds, disconnect power and adjust the linkage and angles.

## Project status

This is a basic educational prototype. Hardware behavior depends on the sensor, servo and mechanical assembly. The sketch has not been verified on physical hardware in this repository.

## Credits and license

The sketch adapts the MIT licensed [smart-dustbin-arduino](https://github.com/HPusswella/smart-dustbin-arduino) example by Hasith Pusswella. The adaptation adds a bounded echo wait, a timed hold and configurable settings. See [LICENSE](LICENSE) for the upstream copyright notice and license terms.
