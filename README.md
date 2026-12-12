ESP32 Wi-Fi RGB LED Controller

Rajan Robotics – Vision to Reality

Control a WS2812B addressable RGB LED strip using an ESP32 through a Wi-Fi web dashboard. Select colours, adjust brightness and explore dynamic lighting effects directly from a smartphone or computer.

Project Overview

This project demonstrates how an ESP32 can control individually addressable RGB LEDs using a web-based interface.

The ESP32 creates its own Wi-Fi access point and hosts a dashboard. Once connected, users can control the LED strip without installing a separate mobile application.

Features

- Wi-Fi-based LED control
- Smartphone-friendly web dashboard
- RGB colour selection
- Adjustable brightness
- Rainbow lighting effect
- Chase lighting effect
- Solid colour mode
- LED OFF control
- No internet connection required

Hardware Requirements

Component| Quantity
ESP32 DevKit V1| 1
WS2812B RGB LED strip| 1
Regulated 5V power supply| 1
74AHCT125 logic-level shifter| 1
330Ω resistor| 1
1000µF capacitor| 1
Jumper wires| As required

Pin Connections

Component| ESP32 / Supply
WS2812B DIN| GPIO 5 through level shifter and 330Ω resistor
WS2812B 5V| External regulated 5V
WS2812B GND| Common GND
ESP32 GND| Common GND
Level shifter VCC| 5V
Level shifter GND| Common GND

Connect the ESP32 GPIO 5 signal to the input of the 74AHCT125. Connect its corresponding output to the LED strip DIN through the 330Ω resistor.

Connect the 1000µF capacitor across the LED strip's 5V and GND supply input.

Software Requirements

- Arduino IDE
- ESP32 board package
- Adafruit NeoPixel library

Install the library through:

Arduino IDE → Library Manager → Search for Adafruit NeoPixel → Install

Wi-Fi Configuration

The ESP32 creates a Wi-Fi access point.

Parameter| Value
SSID| Rajan_Robotics
Password| RR123456
Dashboard IP| 192.168.4.1

How to Use

1. Upload the Arduino sketch to the ESP32.
2. Power the ESP32 and LED strip using their appropriate supplies.
3. Connect your smartphone to "Rajan_Robotics".
4. Enter the password "RR123456".
5. Open "http://192.168.4.1" in a browser.
6. Select a colour using the colour picker.
7. Adjust brightness using the slider.
8. Try Rainbow and Chase effects.
9. Select OFF to switch off the LED strip.

Working Principle

1. The ESP32 operates as a Wi-Fi access point.
2. A web server hosted on the ESP32 displays the control dashboard.
3. The user selects a colour, brightness or lighting effect.
4. The browser sends the selected settings to the ESP32.
5. The ESP32 processes the request and controls the WS2812B strip using its digital data signal.

Applications

- Smart room lighting
- Decorative lighting
- IoT-based lighting systems
- Smart home prototypes
- Embedded systems learning
- RGB lighting demonstrations

Learning Outcomes

- ESP32 Wi-Fi access point configuration
- Web server programming
- HTML-based control dashboard
- Addressable RGB LED operation
- WS2812B communication
- PWM-style brightness control through LED data
- IoT device control

Safety and Power Considerations

- Do not power a long LED strip directly from the ESP32.
- Use a suitable regulated 5V external supply.
- Connect all grounds together.
- Use a 74AHCT125 level shifter for reliable 3.3V-to-5V data signalling.
- Observe the LED strip's DIN direction.
- Choose the power supply based on LED count and expected brightness.
- Avoid short circuits and exposed wiring.

Project Information

Project Number: 16
Project Name: ESP32 Wi-Fi RGB LED Controller
Organisation: Rajan Robotics
Tagline: Vision to Reality
Registration: UDYAM-TN-27-0023934

License

This project is provided for educational and demonstration purposes. You may adapt it for learning and non-commercial projects with appropriate attribution.

---

![ESP32 Wi-Fi RGB LED Controller - Rajan Robotics](images/ESP32_WiFi_RGB_LED_Controller.png)

---

Rajan Robotics – Vision to Reality
