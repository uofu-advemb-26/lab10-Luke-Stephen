find_program(OPENOCD openocd)
find_program(PICOTOOL picotool)

# Defines one Lab 10 scenario executable plus flash_<name> / openocd_<name> targets.
# Extra arguments are additional libraries to link.
function(lab10_scenario name)
    add_executable(${name} ${name}.c)

    pico_set_program_name(${name} "${name}")
    pico_set_program_version(${name} "0.1")

    # UART stdio only: USB must be unplugged while measuring.
    pico_enable_stdio_uart(${name} 1)
    pico_enable_stdio_usb(${name} 0)

    target_link_libraries(${name} PRIVATE pico_stdlib ${ARGN})

    pico_add_extra_outputs(${name})

    add_custom_target(flash_${name} ${PICOTOOL} load -f $<TARGET_FILE:${name}> DEPENDS ${name})
    add_custom_target(openocd_${name} ${OPENOCD} -s ${OPENOCD_PATH} -f interface/cmsis-dap.cfg -f target/rp2040.cfg -c "adapter speed 5000" -c "program $<TARGET_FILE:${name}> verify reset exit" DEPENDS ${name})
endfunction()

# Note: none of these link pico_cyw43_arch, so the wireless chip is never powered up.
lab10_scenario(blink_sleep)
lab10_scenario(blink_freertos FreeRTOS-Kernel-Heap4)
lab10_scenario(busy_loop)
lab10_scenario(wfi_interrupt hardware_irq)
lab10_scenario(sleep_alarm hardware_sleep hardware_rtc)
lab10_scenario(dormant_gpio hardware_sleep)
lab10_scenario(reg_dump)
