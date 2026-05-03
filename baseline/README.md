# Baseline Variation: Arduino + GSM (SMS Alerts)

This variation provides a robust, offline-capable panic button using an Arduino Uno and a SIM800L GSM module. It relies on standard cellular networks to send an SMS text message to pre-configured emergency contacts.

## Bill of Materials (BOM)

| Component | Quantity | Role |
| :--- | :--- | :--- |
| **Arduino Uno** | 1 | Core microcontroller for logic execution and signal processing. |
| **SIM800L GSM Module** | 1 | Handles AT commands to interface with cellular networks and transmit SMS messages. |
| **Push Button (Tactile)** | 1 | The physical trigger for the panic sequence. |
| **10kΩ Resistor** | 1 | Pull-down resistor to ensure a stable LOW state on the Arduino pin when the button is unpressed. |
| **Active Buzzer** | 1 | Provides a loud local acoustic deterrent when the alarm is triggered. |
| **3.7V LiPo Battery** | 1 | Dedicated high-current power source required for the SIM800L module (can draw 2A bursts). |

## Pin Connection Map

| Microcontroller (Arduino Uno) | Peripheral | Peripheral Pin |
| :--- | :--- | :--- |
| **D2** | Push Button | Terminal 1 (Terminal 2 connects to 5V) |
| **GND** | Push Button | Terminal 1 (via 10kΩ Pull-down to GND) |
| **D10** (Software RX) | SIM800L | TXD |
| **D11** (Software TX) | SIM800L | RXD |
| **D8** | Active Buzzer | Positive (+) |
| **GND** | Active Buzzer | Negative (-) |
| **External 3.7V** | SIM800L | VCC |
| **GND** | SIM800L | GND (Must share Common GND with Arduino) |

## Logic & Implementation
1. The Arduino initializes `SoftwareSerial` to communicate with the SIM800L at 9600 baud.
2. The `loop()` continuously monitors Pin 2 for a state change.
3. Once the button goes HIGH (and is software-debounced to prevent ghost triggers), the local buzzer activates.
4. The Arduino sends AT commands (`AT+CMGF=1` for text mode, `AT+CMGS="..."` for destination) to the SIM800L to format and transmit the SOS message.
5. A cooldown period is enforced via `millis()` to prevent spamming SMS messages if the button is held down.
