// Scenario 5: SLEEP mode woken by the RTC alarm (RP2040 datasheet 2.11.5.1).
// Based on pico-playground/sleep/hello_sleep/hello_sleep_alarm.c, changed to loop
// so you can watch the meter go between "awake" and "asleep" values:
//   awake  ~2 s : LED on, running from XOSC (12 MHz), PLLs off
//   asleep 10 s : LED off, only clk_rtc enabled in SLEEP_EN0/1, core in deep sleep
//
// What sleep_run_from_xosc() + sleep_goto_sleep_until() do, matched to the datasheet:
//   1. clk_ref and clk_sys switched to XOSC, clk_usb and clk_adc stopped,
//      clk_rtc = XOSC / 256 = 46875 Hz, clk_peri = clk_sys.
//   2. pll_sys and pll_usb powered down, ROSC disabled.
//   3. SLEEP_EN0 = CLK_RTC_RTC only, SLEEP_EN1 = 0.
//   4. RTC alarm armed, SCB->SCR.SLEEPDEEP set, then WFI.
//
// UART output is at 115200 on GP0. The library re-runs setup_default_uart() after the
// clock change, so the baud rate stays correct.

#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/sleep.h"
#include "hardware/rtc.h"
#include "hardware/clocks.h"
#include "hardware/structs/scb.h"
#include "lab10_pins.h"

#define SLEEP_SECONDS 10

static volatile bool awake;

static void sleep_callback(void) {
    awake = true;
}

// sleep_goto_sleep_until() leaves SLEEPDEEP set and SLEEP_EN restricted to the RTC.
// Undo that after waking. Otherwise the next WFE/WFI (sleep_ms uses WFE) would
// deep-sleep with the timer clock gated and never wake up.
static void recover_from_sleep(uint32_t scr, uint32_t en0, uint32_t en1) {
    scb_hw->scr = scr;
    clocks_hw->sleep_en0 = en0;
    clocks_hw->sleep_en1 = en1;
}

int main(void) {
    stdio_init_all();

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    printf("Hello Sleep!\n");
    printf("Switching to XOSC\n");
    uart_default_tx_wait_blocking();

    sleep_run_from_xosc();
    printf("Running from XOSC\n");

    uint32_t scr = scb_hw->scr;
    uint32_t en0 = clocks_hw->sleep_en0;
    uint32_t en1 = clocks_hw->sleep_en1;

    rtc_init();

    // Arbitrary start time. The alarm is SLEEP_SECONDS later.
    datetime_t t = {
        .year = 2020, .month = 6, .day = 5, .dotw = 5,
        .hour = 15, .min = 45, .sec = 0
    };
    datetime_t t_alarm = t;
    t_alarm.sec = SLEEP_SECONDS;

    while (true) {
        // Awake period
        gpio_put(LED_PIN, 1);
        sleep_ms(2000);
        gpio_put(LED_PIN, 0);

        // Sleep period
        rtc_set_datetime(&t);
        sleep_us(64); // let the RTC take the new time (needs a few clk_rtc cycles)
        awake = false;
        printf("Sleeping for %d seconds\n", SLEEP_SECONDS);
        uart_default_tx_wait_blocking();

        sleep_goto_sleep_until(&t_alarm, sleep_callback);
        // Execution resumes here after the RTC interrupt.
        recover_from_sleep(scr, en0, en1);

        printf(awake ? "RTC woke us up\n" : "Woke up early (not the RTC)\n");
    }
}
