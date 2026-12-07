# Working System
The ZMPT101B and ACS712 give AC voltage and current signals. The ESP32 samples them, removes the DC offset
and calculates RMS voltage and current. Power = V x I and energy (kWh) is accumulated every second.
The LCD shows voltage, current, power and energy; the Serial Monitor also prints the bill amount.
Calibrate V_CAL and I_CAL by comparing with a multimeter and a known load (e.g. a 60 W bulb).
