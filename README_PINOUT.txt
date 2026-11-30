FloodMon starter pin map (ESP32 DevKit)

HC-SR04 TRIG -> GPIO 5
HC-SR04 ECHO -> GPIO 18 via voltage divider (do NOT connect 5V Echo directly)
Water-quality sensor analog output -> GPIO 34 (ADC1)
Buzzer control -> GPIO 26 (use a transistor driver if module/load requires it)
DFPlayer TX -> ESP32 GPIO 16 (UART2 RX)
DFPlayer RX <- ESP32 GPIO 17 (UART2 TX; consider series resistor)

Power and grounds must be planned carefully. Do not power high-current loads directly from ESP32 GPIO pins.
The code's thresholds are illustrative and must be calibrated with the actual sensors.
