// Scenario 3: 100% CPU utilization with a multiply-heavy busy loop.
//
// Optimizations are disabled so the compiler cannot fold the loop away
// (with -O2 the loop body has no observable side effects and would be deleted).
#pragma GCC optimize ("O0")

#include "pico/stdlib.h"
#include "lab10_pins.h"

int main(void) {
    stdio_init_all();

    // LED steadily on to show the board is running. Subtract its known current.
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_put(LED_PIN, 1);

    // volatile also keeps the store, as a second guard against optimization.
    volatile uint32_t k;
    while (1) {
        for (int i = 0; i < 30; i++) {
            uint32_t j = 0;
            j = ((~j >> i) + 1) * 27644437;
            k = j;
        }
    }
    (void)k;
}
