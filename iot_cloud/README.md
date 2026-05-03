# Cloud/IoT Variation: ESP32 + Telegram Bot API

This variation utilizes the onboard Wi-Fi capabilities of the ESP32 to send instant messaging alerts via a Telegram Bot. This method is exceptionally fast and free of per-message carrier charges, provided the device has access to a Wi-Fi network (such as a tethered mobile hotspot).

## Bill of Materials (BOM)

| Component | Quantity | Role |
| :--- | :--- | :--- |
| **ESP32 Development Board** | 1 | Microcontroller handling GPIO logic and the Wi-Fi/SSL network stack. |
| **Push Button (Tactile)** | 1 | The physical trigger for the panic sequence. |
| **10kΩ Resistor** | 1 | Pull-down resistor. |
| **Active Buzzer** | 1 | Provides a loud local acoustic deterrent. |
| **Portable Power Bank** | 1 | Standard 5V USB power supply for the ESP32 to ensure portability. |

## Pin Connection Map

| Microcontroller (ESP32) | Peripheral | Peripheral Pin |
| :--- | :--- | :--- |
| **D4 (GPIO 4)** | Push Button | Terminal 1 (Terminal 2 connects to 3.3V) |
| **GND** | Push Button | Terminal 1 (via 10kΩ Pull-down to GND) |
| **D5 (GPIO 5)** | Active Buzzer | Positive (+) |
| **GND** | Active Buzzer | Negative (-) |

## Logic & Implementation
1. The ESP32 connects to the defined Wi-Fi SSID upon boot and establishes an SSL connection context.
2. It secures a connection to the Telegram API using the `UniversalTelegramBot` library and `WiFiClientSecure`.
3. The `loop()` continuously polls GPIO 4 with software debouncing.
4. When pressed, the ESP32 sounds the buzzer via GPIO 5.
5. An HTTP POST request is triggered to the Telegram API, dispatching the SOS message via the Bot directly to a specified Chat ID.
