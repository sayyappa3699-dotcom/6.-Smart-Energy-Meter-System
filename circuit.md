# Circuit / Design

Components: ESP32, ZMPT101B voltage sensor module, ACS712-20A current sensor, 16x2 I2C LCD, 5V supply

## Connections
ZMPT101B VCC -> 5V | GND -> GND | OUT -> GPIO35
ACS712   VCC -> 5V | GND -> GND | OUT -> voltage divider -> GPIO34
         (divider 10k/20k: OUT -> 10k -> GPIO34 -> 20k -> GND, ratio 0.667, because ESP32 pins accept max 3.3V)
LCD VCC -> 5V | GND -> GND | SDA -> GPIO21 | SCL -> GPIO22
Load: ACS712 is connected in series with the live wire of the load.

## Block diagram
[AC load] -> [ACS712 current] --\
[AC mains] -> [ZMPT101B voltage] -+--> [ESP32] --> [LCD: V, I, P, kWh, bill]

Add your circuit screenshot here as circuit.png
