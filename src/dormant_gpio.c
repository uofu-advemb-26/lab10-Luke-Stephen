// Scenario 6: DORMANT mode woken by a GPIO edge (RP2040 datasheet 2.11.5.2).
// Based on pico-playground/sleep/hello_dormant/hello_dormant_gpio.c, changed to loop:
//   awake  ~2 s : LED on, running from XOSC
//   dormant     : LED off, XOSC stopped, so every clock is off, until a rising edge on INPUT_PIN
//
// Wake it with a push button from INPUT_PIN to 3V3 (the pull-down holds it low),
// or with a single pulse from the signal generator (0 V to 3.3 V only).

#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/sleep.h"
#include "lab10_pins.h"

int main(void) {
    stdio_init_all();

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    // A floating pin would pick up noise and cause spurious wakeups.
    gpio_init(INPUT_PIN);
    gpio_set_dir(INPUT_PIN, GPIO_IN);
    gpio_pull_down(INPUT_PIN);

    printf("Hello Dormant GPIO!\n");
    printf("Switching to XOSC\n");
    uart_default_tx_wait_blocking();

    sleep_run_from_xosc();
    printf("Running from XOSC\n");

    while (true) {
        gpio_put(LED_PIN, 1);
        sleep_ms(2000);
        gpio_put(LED_PIN, 0);

        printf("Going dormant until GPIO %d goes edge high\n", INPUT_PIN);
        uart_default_tx_wait_blocking();

        sleep_goto_dormant_until_edge_high(INPUT_PIN);
        // XOSC restarts on the edge, and execution resumes here.

        printf("Woke up from dormant\n");
    }
}
