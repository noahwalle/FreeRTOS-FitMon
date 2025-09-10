# /*
#  * Test Suite CMake
#  * Mark Day, Noah Walle, Nicholas Dewhurst 
#  * ENCE464 2025
#  */

cmake_minimum_required(VERSION 3.16 FATAL_ERROR)
project(FitnessTrackerTests LANGUAGES C)

enable_testing()
add_subdirectory(unity)

add_compile_definitions(UNIT_TEST)

set(SRC_DIR ../target/src)
set(TARGET_DIR ../target)
set(MOCKS_DIR mocks)
set(TIVAWARE_DIR ../target/libs/tivaware)
set(FREERTOS_DIR ../target/libs/freertos/include)

# Average module
add_unity_test(test_average 
    test_average.c 
    ${SRC_DIR}/average.c)
target_include_directories(test_average PRIVATE ${SRC_DIR})

# ADC_read module
add_unity_test(test_adc_read 
    test_adc_read.c
    ${SRC_DIR}/ADC_read.c
    ${SRC_DIR}/mutex.c
    ${SRC_DIR}/HAL/ADC_HAL_tiva.c
    ${MOCKS_DIR}/tiva_mocks/adc_mock.c
    ${MOCKS_DIR}/tiva_mocks/sysctl_mock.c
    ${MOCKS_DIR}/average_mock.c
    ${MOCKS_DIR}/FreeRTOS_mock.c)
target_include_directories(test_adc_read PRIVATE    ${SRC_DIR}
                                                    ${MOCKS_DIR}
                                                    ${TIVAWARE_DIR}
                                                    ${FREERTOS_DIR}
                                                    ${TARGET_DIR}
                                                    ${FREERTOS_DIR}/../portable/GCC/ARM_CM4F)
target_compile_definitions(test_adc_read PRIVATE TESTING)

# Comms module
add_unity_test(test_comms 
   test_comms.c
   ${SRC_DIR}/comms.c
   ${MOCKS_DIR}/comms_protocol_mock.c
   ${MOCKS_DIR}/FreeRTOS_mock.c
   ${MOCKS_DIR}/accl_manager_mock.c
   ${MOCKS_DIR}/display_manager_mock.c
   ${MOCKS_DIR}/input_manager_mock.c
   ${MOCKS_DIR}/wireless_control_mock.c
   ${MOCKS_DIR}/workout_mock.c
   ${MOCKS_DIR}/tiva_mocks/sysctl_mock.c
   ${MOCKS_DIR}/tiva_mocks/uart_mock.c)
target_include_directories(test_comms PRIVATE   ${SRC_DIR}
                                                ${SRC_DIR}/HAL
                                                ${MOCKS_DIR}
                                                ${FREERTOS_DIR}
                                                ${TIVAWARE_DIR}
                                                ${TARGET_DIR}
                                                ${FREERTOS_DIR}/../portable/GCC/ARM_CM4F)

# Comms uart module
add_unity_test(test_comms_uart 
    test_comms_uart.c 
    ${SRC_DIR}/HAL/comms_uart.c
    ${MOCKS_DIR}/tiva_mocks/sysctl_mock.c
    ${MOCKS_DIR}/tiva_mocks/uart_mock.c
    ${MOCKS_DIR}/tiva_mocks/gpio_mock.c)
target_include_directories(test_comms_uart PRIVATE ${SRC_DIR} ${SRC_DIR}/HAL/ ${MOCKS_DIR} ${TIVAWARE_DIR})

# switch hal module
add_unity_test(test_switch_hal
    test_switch_hal.c
    ${SRC_DIR}/HAL/switch_hal_tiva.c
    ${MOCKS_DIR}/tiva_mocks/sysctl_mock.c
    ${MOCKS_DIR}/tiva_mocks/gpio_mock.c)
target_include_directories(test_switch_hal PRIVATE ${SRC_DIR}/HAL/ ${MOCKS_DIR}/tiva_mocks/ ${TIVAWARE_DIR} ${TIVAWARE_DIR}/inc/)

# switch module
add_unity_test(test_switch
    test_switch.c
    ${SRC_DIR}/switch.c
    ${MOCKS_DIR}/switch_HAL_mock.c)
target_include_directories(test_switch PRIVATE ${SRC_DIR} ${SRC_DIR}/HAL ${MOCKS_DIR})

# Button module
add_unity_test(test_buttons
    test_buttons.c 
    ${SRC_DIR}/buttons.c
    ${MOCKS_DIR}/buttons_HAL_mock.c)
target_include_directories(test_buttons PRIVATE ${SRC_DIR} ${SRC_DIR}/HAL ${MOCKS_DIR} ${TIVAWARE_DIR})

# Button HAL module
add_unity_test(test_buttons_HAL
    test_buttons_HAL.c 
    ${SRC_DIR}/HAL/buttons_HAL_tiva.c
    ${MOCKS_DIR}/tiva_mocks/sysctl_mock.c
    ${MOCKS_DIR}/tiva_mocks/gpio_mock.c)
target_include_directories(test_buttons_HAL PRIVATE ${SRC_DIR} ${SRC_DIR}/HAL ${MOCKS_DIR} ${TIVAWARE_DIR})
target_compile_definitions(test_buttons_HAL PRIVATE TEST)

# display_manager module
add_unity_test(test_display_manager 
    test_display_manager.c
    ${SRC_DIR}/display_manager.c
    ${SRC_DIR}/HAL/OLED_HAL_tiva.c
    ${TIVAWARE_DIR}/utils/ustdlib.c
    ${MOCKS_DIR}/tiva_mocks/adc_mock.c
    ${MOCKS_DIR}/tiva_mocks/sysctl_mock.c
    ${MOCKS_DIR}/FreeRTOS_mock.c
    ${MOCKS_DIR}/workout_mock.c
    ${MOCKS_DIR}/accl_manager_mock.c
    ${MOCKS_DIR}/mutex_mock.c
    ${MOCKS_DIR}/OrbitOLEDInterface_mock.c)
target_include_directories(test_display_manager PRIVATE     ${SRC_DIR}
                                                            ${MOCKS_DIR}
                                                            ${FREERTOS_DIR}
                                                            ${TIVAWARE_DIR}
                                                            ${TARGET_DIR}
                                                            ${TARGET_DIR}/libs
                                                            ${FREERTOS_DIR}/../portable/GCC/ARM_CM4F)

# Workout Module
add_unity_test(test_workout
    test_workout.c
    ${SRC_DIR}/workout.c
    ${SRC_DIR}/mutex.c
    ${MOCKS_DIR}/accl_manager_mock.c
    ${MOCKS_DIR}/FreeRTOS_mock.c
    ${MOCKS_DIR}/ADC_read_mock.c
    ${MOCKS_DIR}/display_manager_mock.c
)
target_include_directories(test_workout PRIVATE ${SRC_DIR}
                                                ${MOCKS_DIR} 
                                                ${TIVAWARE_DIR}
                                                ${FREERTOS_DIR} 
                                                ${TARGET_DIR} 
                                                ${FREERTOS_DIR}/../portable/GCC/ARM_CM4F
                                                ${TARGET_DIR}/libs)

# commands module
add_unity_test(test_wireless_control
   test_wireless_control.c
   ${SRC_DIR}/wireless_control.c
   ${MOCKS_DIR}/FreeRTOS_mock.c
   ${MOCKS_DIR}/accl_manager_mock.c
   ${MOCKS_DIR}/display_manager_mock.c
   ${MOCKS_DIR}/input_manager_mock.c
   ${MOCKS_DIR}/workout_mock.c
   ${MOCKS_DIR}/tiva_mocks/sysctl_mock.c
   ${MOCKS_DIR}/tiva_mocks/uart_mock.c)
target_include_directories(test_wireless_control PRIVATE ${SRC_DIR}
                                                         ${SRC_DIR}/HAL
                                                         ${MOCKS_DIR}
                                                         ${FREERTOS_DIR}
                                                         ${TIVAWARE_DIR}
                                                         ${TARGET_DIR}
                                                         ${FREERTOS_DIR}/../portable/GCC/ARM_CM4F)

# mutex module
add_unity_test(test_mutex 
    test_mutex.c
    ${SRC_DIR}/mutex.c
    ${MOCKS_DIR}/FreeRTOS_mock.c)
target_include_directories(test_mutex PRIVATE   ${SRC_DIR}
                                                ${MOCKS_DIR}
                                                ${FREERTOS_DIR}
                                                ${TARGET_DIR}
                                                ${FREERTOS_DIR}/../portable/GCC/ARM_CM4F)
