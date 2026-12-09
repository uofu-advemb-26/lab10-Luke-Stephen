// Scenario 1: blink an external LED, using sleep_ms() as the delay.
//
// sleep_ms() in the Pico SDK does not busy-wait: it arms a timer alarm and
// executes WFE until the alarm fires, so the core is mostly idle (clocks still run).

#include "pico/stdlib.h"
#include "lab10_pins.h"

int main(void) {
    stdio_init_all();

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    while (true) {
        gpio_put(LED_PIN, 1);
        sleep_ms(500);
        gpio_put(LED_PIN, 0);
        sleep_ms(500);
    }
}
