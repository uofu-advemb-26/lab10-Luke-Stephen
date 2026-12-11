// Scenario 4: toggle the LED GPIO from an interrupt driven by an external signal,
// with the main loop sleeping in WFI between interrupts.
//
// Drive INPUT_PIN with the signal generator: square wave, 0 V low / 3.3 V high
// (offset 1.65 V, 3.3 Vpp), and NEVER above 3.3 V or below 0 V.
// Try for example 1 kHz, 10 kHz, 100 kHz, and 1 MHz.
//
// LED_PIN toggles on every rising edge, so it outputs f_in / 2. Put a scope on it to see
// whether the ISR keeps up at high frequencies.

#include "pico/stdlib.h"
#include "hardware/irq.h"
#include "hardware/sync.h"
#include "lab10_pins.h"

// Raw handler (instead of gpio_set_irq_callback) to keep the ISR as short as possible,
// so it can keep up at higher input frequencies.
static void gpio_isr(void) {
    gpio_acknowledge_irq(INPUT_PIN, GPIO_IRQ_EDGE_RISE);
    gpio_xor_mask(1u << LED_PIN);
}

int main(void) {
    stdio_init_all();

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    gpio_init(INPUT_PIN);
    gpio_set_dir(INPUT_PIN, GPIO_IN);
    gpio_pull_down(INPUT_PIN);

    gpio_set_irq_enabled(INPUT_PIN, GPIO_IRQ_EDGE_RISE, true);
    irq_set_exclusive_handler(IO_IRQ_BANK0, gpio_isr);
    irq_set_enabled(IO_IRQ_BANK0, true);

    while (true) {
        __wfi();
    }
}
