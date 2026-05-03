# Emergency Panic Button for Women Safety

## 1. Project Overview & Working Principle
The **Emergency Panic Button** is a rapid-response wearable or portable device designed for personal safety. 
When triggered, the system immediately alerts predefined contacts (via SMS, App Notification, or Cloud Services) and activates a local deterrent (like a high-decibel buzzer). 

**Scientific/Engineering Principle**:
The system operates on an interrupt-driven or polling-based event detection mechanism. A momentary tactile switch acts as the primary input sensor. The microcontroller continuously monitors the state of this GPIO pin. Upon detecting a state change (e.g., HIGH to LOW indicating a press), the firmware executes an emergency sub-routine. This routine sequences local hardware (Buzzer) and serial/network communication protocols (AT Commands for GSM, or HTTP/REST API for Wi-Fi) to dispatch an SOS payload.

## 2. Component Variations (The Multi-Guide Approach)
To maintain an organized and scalable codebase, this project is divided into distinct hardware variations. Please navigate to the respective directories for complete guides, Bill of Materials, and Pin Maps:

*   **[`/baseline`](./baseline/)** - **Standalone GSM/SMS version** using Arduino Uno and SIM800L. Ideal for areas without Wi-Fi, relying on standard cellular networks.
*   **[`/iot_cloud`](./iot_cloud/)** - **Connected version** using ESP32 and Telegram Bot API. Ideal for Wi-Fi zones or mobile hotspot tethering, offering instant push notifications.

## 3. Extended Features (Future Roadmap)
*   **GPS Integration (Neo-6M)**: Embed live coordinates (Latitude/Longitude) and a Google Maps link directly into the SOS message payload.
*   **Deep Sleep Optimization**: Implement hardware interrupts to wake the ESP32 from Deep Sleep only when the button is pressed, potentially extending battery life to several months.
*   **Fall Detection**: Integrate an MPU6050 accelerometer to automatically trigger an SOS if a sudden fall or high-G impact is detected.
*   **Wearable Form Factor**: Port the physical design to a LilyPad Arduino or ESP32-C3 SuperMini with a coin-cell or small LiPo battery for a smartwatch-like footprint.

## 4. Technical Constraints
*   **Power Requirements**: GSM modules (like the SIM800L) require current bursts up to 2A during transmission. A standard Arduino 5V pin cannot supply this; a dedicated 3.7V LiPo battery or an external buck converter is absolutely necessary.
*   **Debouncing**: Mechanical switches suffer from contact bounce. Software debouncing (checking state with a `millis()` delay) is implemented to prevent sending multiple, expensive SOS messages for a single button press.
*   **Connectivity Dependency**: The Baseline GSM model relies on 2G/LTE network availability (depending on the module). The IoT model relies on continuous Wi-Fi connection. Both are subject to environmental dead zones.
