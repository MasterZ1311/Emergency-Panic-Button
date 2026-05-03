# Feature 1: GPS Tracking Integration

An SOS message is significantly more effective if it includes the victim's exact location. This guide adds a **NEO-6M GPS Module** to the ESP32 Cloud setup, appending a Google Maps link to the Telegram alert.

*Note: We use the ESP32 for this instead of the Arduino Uno because the ESP32 has multiple Hardware Serial ports, ensuring stable communication with the GPS module.*

## Bill of Materials (Addition)
| Component | Quantity | Role |
| :--- | :--- | :--- |
| **NEO-6M GPS Module** | 1 | Communicates with satellites to determine precise Latitude and Longitude. |

## Pin Connection Map (ESP32 -> NEO-6M)
| ESP32 Pin | NEO-6M Pin |
| :--- | :--- |
| **3.3V** | VCC |
| **GND** | GND |
| **TX2 (GPIO 17)** | RX |
| **RX2 (GPIO 16)** | TX |

## Implementation Logic
1. We utilize `HardwareSerial Serial2` on the ESP32 to read NMEA sentences from the NEO-6M.
2. The `TinyGPSPlus` library parses these sentences into readable Latitude and Longitude floats.
3. When the panic button is pressed, the code generates a string: `https://maps.google.com/?q=[LAT],[LON]`.
4. This URL is appended to the Telegram SOS message. If the GPS hasn't secured a satellite lock yet, it falls back to a standard SOS message.
