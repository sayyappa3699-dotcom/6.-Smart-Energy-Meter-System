# Documentation

## 1. Introduction
A smart energy meter measures electricity use digitally so consumers can monitor consumption and bills.

## 2. Components
- ESP32: controller
- ZMPT101B: AC voltage sensor
- ACS712-20A: current sensor
- 16x2 I2C LCD: display

## 3. Working Principle
RMS voltage and current are calculated from sampled sensor signals. Power = V x I, and energy is the
sum of power over time, converted to kWh and multiplied by the tariff to get the bill.

## 4. Setup Steps
1. Install the LiquidCrystal I2C library and the ESP32 board package
2. Connect the circuit as per 1-circuit-design/circuit.md
3. Calibrate V_CAL and I_CAL with a multimeter
4. Upload energy_meter.ino and open Serial Monitor (115200)

## 5. Safety
Mains voltage is dangerous. Build and test under supervision, with proper insulation and enclosure.

## 6. Conclusion and Future Scope
Low-cost digital energy monitoring. Future: WiFi/IoT dashboard, overload alert, power factor measurement.
