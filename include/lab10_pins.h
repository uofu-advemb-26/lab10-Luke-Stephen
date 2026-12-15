#ifndef LAB10_PINS_H
#define LAB10_PINS_H

// Shared wiring for every Lab 10 scenario.
//
//   GP15 (physical pin 20) -> external LED anode -> LED cathode -> resistor -> GND
//   GP14 (physical pin 19) <- signal generator / wake button (0 V to 3.3 V ONLY)
//   GP0  (physical pin 1)  -> UART0 TX -> serial converter RX (115200 8N1)
//   GP1  (physical pin 2)  <- UART0 RX <- serial converter TX
//
// LED current is about (3.3 V - Vf_led) / R. Subtract it from your readings when
// the LED is on, so you can compare the chip's own consumption between scenarios.

#define LED_PIN   15
#define INPUT_PIN 14

#endif
