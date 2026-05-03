# Feature 3: Hardware Enhancements (Power & Haptics)

A practical panic button must be portable and discreet. A loud buzzer might agitate an attacker, and requiring a wall plug defeats the purpose of the device.

## 3.1 Silent Haptic Feedback (Vibration Motor)
Instead of a loud piezo buzzer, use a small coin vibration motor. This provides tactile confirmation to the victim that the button press was registered and the message is being sent, without alerting anyone else.

**Wiring:**
Connect the Vibration Motor exactly like an LED:
*   **ESP32/Arduino Pin** -> Positive lead of Vibration Motor.
*   **GND** -> Negative lead.
*(Note: If the motor draws more than 20mA, you must use an NPN transistor like the 2N2222 to switch the motor, protecting the microcontroller pin).*

**Code Change:**
Simply replace `digitalWrite(BUZZER_PIN, HIGH)` with `digitalWrite(VIBRATION_PIN, HIGH)`.

## 3.2 Rechargeable Power Management (TP4056)
To make the device truly wearable, we power it using a flat 3.7V Lithium-Polymer (LiPo) cell.

**The Problem:** Microcontrollers require stable voltage, and LiPo batteries can be dangerously over-discharged. 
**The Solution:** The **TP4056 Module (with Battery Protection)**.

**Wiring:**
1.  **LiPo Battery (+ and -)** connects to **B+ and B-** on the TP4056.
2.  **OUT+** on the TP4056 connects to the **5V / VIN** pin of the Arduino/ESP32 (via a boost converter if required, or directly to 3.3V pin if using a low-dropout regulator setup).
3.  **OUT-** connects to **GND**.

*Benefit:* You can now charge the panic button using a standard Micro-USB or USB-C cable, exactly like a smartphone.
