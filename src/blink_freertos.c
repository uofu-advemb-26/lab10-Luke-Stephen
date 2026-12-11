// Scenario 2: blink an external LED from a FreeRTOS task.
//
// Note: with configUSE_TICKLESS_IDLE = 0 and no idle hook, the FreeRTOS idle task
// spins in a loop instead of executing WFI, and the 1 kHz tick interrupt keeps firing.
// Compare the result with blink_sleep.

#include "FreeRTOS.h"
#include "task.h"

#include "pico/stdlib.h"
#include "lab10_pins.h"

#define BLINK_TASK_PRIORITY   (tskIDLE_PRIORITY + 1UL)
#define BLINK_TASK_STACK_SIZE configMINIMAL_STACK_SIZE

static void blink_task(__unused void *params) {
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    while (true) {
        gpio_xor_mask(1u << LED_PIN);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

int main(void) {
    stdio_init_all();

    xTaskCreate(blink_task, "BlinkThread", BLINK_TASK_STACK_SIZE, NULL,
                BLINK_TASK_PRIORITY, NULL);
    vTaskStartScheduler();

    // Only reached if the scheduler could not start.
    while (true) {
    }
}
