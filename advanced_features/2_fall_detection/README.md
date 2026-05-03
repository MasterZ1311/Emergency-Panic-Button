# Feature 2: Automated Fall Detection

In many emergency scenarios (e.g., an assault or medical emergency), the user may be knocked to the ground and unable to press the manual panic button. This feature adds an **MPU6050 Accelerometer/Gyroscope** to automate the SOS trigger based on impact and orientation.

## Bill of Materials (Addition)
| Component | Quantity | Role |
| :--- | :--- | :--- |
| **MPU6050 Module** | 1 | 6-DoF IMU. Measures acceleration (G-force) and rotation to detect falls. |

## Pin Connection Map (ESP32 -> MPU6050)
*The MPU6050 uses the I2C protocol.*

| ESP32 Pin | MPU6050 Pin |
| :--- | :--- |
| **3.3V** | VCC |
| **GND** | GND |
| **GPIO 21** | SDA (Data) |
| **GPIO 22** | SCL (Clock) |

## Implementation Logic
1. The ESP32 continuously reads the total acceleration vector from the MPU6050 ($A_{total} = \sqrt{x^2 + y^2 + z^2}$).
2. **Lower Threshold (Freefall):** If the device drops, acceleration momentarily approaches 0g.
3. **Upper Threshold (Impact):** When the device hits the ground, acceleration spikes heavily (e.g., > 2.5g).
4. If the code detects a Freefall followed immediately by an Impact, it classifies it as a "Fall".
5. To prevent false alarms (e.g., dropping the device by accident), the code can wait 10 seconds. If the user doesn't press the manual button to "cancel" the alarm, the SOS is dispatched automatically.
