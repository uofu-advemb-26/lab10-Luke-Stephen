// Helper for the "default register values" activity: prints the CLOCKS
// WAKE_EN0/1, SLEEP_EN0/1 and ENABLED0/1 registers over UART (GP0, 115200),
// to compare with the reset values in the datasheet (section 2.15.7, CLOCKS registers).
//
// These are read after the SDK boot code runs. It reconfigures clocks but does not
// write WAKE_EN/SLEEP_EN, so those should still hold their reset values.

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/structs/clocks.h"

int main(void) {
    stdio_init_all();
    sleep_ms(1000);

    while (true) {
        printf("WAKE_EN0  = 0x%08lx\n", (unsigned long)clocks_hw->wake_en0);
        printf("WAKE_EN1  = 0x%08lx\n", (unsigned long)clocks_hw->wake_en1);
        printf("SLEEP_EN0 = 0x%08lx\n", (unsigned long)clocks_hw->sleep_en0);
        printf("SLEEP_EN1 = 0x%08lx\n", (unsigned long)clocks_hw->sleep_en1);
        printf("ENABLED0  = 0x%08lx\n", (unsigned long)clocks_hw->enabled0);
        printf("ENABLED1  = 0x%08lx\n\n", (unsigned long)clocks_hw->enabled1);
        sleep_ms(2000);
    }
}
