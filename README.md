# Vending machine electronics

**AVM Electronics · Co-founder and electronics designer**

I co-founded AVM Electronics with a fellow student. I designed inventory-monitoring circuits and programmed the main microcontroller in C++. I also built the initial website, worked with suppliers and presented the project to our university incubator, which accepted the team.

The electronics address two separate questions. How can a controller select a shelf and read its sensors with a limited number of pins? How can it command six dispensing mechanisms without generating six PWM signals in software?

## 1. Select a shelf

![Selection circuitry with six labelled branches E1 through E6](figures/shelf-selection.png)

The drawing routes control lines through a first selection stage into six branches labelled **E1–E6**. Each branch addresses a group of sensor positions. Follow a single branch through both diagrams to see how the outgoing selection and returning measurement correspond.

## 2. Read the selected sensor

![Six banks of sensor returns routed to one shared controller input](figures/sensor-readout.png)

The return circuit gathers the six banks into a shared path to the controller. Sharing an input reduces the pin count. The controller then has to coordinate the address and sampling instant so each reading stays associated with the intended shelf.

## 3. Command a dispensing channel

![Arduino Nano and PCA9685 I²C driver connected to six servos](figures/servo-circuit.png)

The Nano sends commands over I²C to a PCA9685. The driver generates the PWM outputs. The [Arduino sketch](firmware/sketch_feb8a/sketch_feb8a.ino) exercises six channels using Wire and the Adafruit PWM Servo Driver library.

| Firmware step | Behaviour |
| --- | --- |
| Initialise | Configure the driver for 60 Hz and initialise six stored positions to zero. |
| Address | Select a driver and channel from the servo index. |
| Convert | Constrain each position to 0–180 and map it to 100–500 PWM counts. |
| Sequence | Advance the stored command by 50 per pass, wait one second between channels and pause ten seconds after a pass. |

The values passed to setPWM are driver counts. Each command stops increasing at 180. This is the **actuator test** from the wider project. The two inventory diagrams document the sensing design separately. The sketch contains no sensor scan or dispense verification.

[Open the three original circuit drawings](figures/) · [Review the servo sketch](firmware/sketch_feb8a/sketch_feb8a.ino) · [Related digital logic project](https://github.com/tahahdsouhail/embedded-control-projects/tree/main/verilog)

---

[Taha Souhail Haddaoui](https://github.com/tahahdsouhail) · [Research portfolio](https://tahahdsouhail.github.io/research/#vending) · [Academic CV](https://tahahdsouhail.github.io/research/Haddaoui_Research_CV.pdf)
