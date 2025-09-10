add_tiva_executable(fitness-tracker
    buttons.c
    UC_libs/i2c_driver.c
    HAL/ADC_HAL_tiva.c
    HAL/accl_HAL_tiva.c 
    HAL/switch_HAL_tiva.c    
    HAL/buttons_HAL_tiva.c   
    HAL/comms_uart.c
    HAL/OLED_HAL_tiva.c
    accl_manager.c
    ADC_read.c
    input_manager.c
    display_manager.c
    comms.c
    step_counter_main.c
    switch.c
    average.c
    mutex.c
    wireless_control.c
    workout.c
)
target_compile_options(fitness-tracker PRIVATE -Wall)
target_link_libraries(fitness-tracker PRIVATE tivaware OrbitOLED freertos::heap-4 m)
add_program_target(fitness-tracker PROGRAM_TARGET program DEBUG_TARGET debug)
