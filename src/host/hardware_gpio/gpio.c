/*
 * Copyright (c) 2020 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "hardware/gpio.h"

// todo weak or replace? probably weak
void gpio_set_function(__unused uint gpio, __unused enum gpio_function fn) {

}

void gpio_pull_up(__unused uint gpio) {

}

void gpio_pull_down(__unused uint gpio) {

}

void gpio_disable_pulls(__unused uint gpio) {

}

void gpio_set_pulls(__unused uint gpio, __unused bool up, __unused bool down) {

}

void gpio_set_irqover(__unused uint gpio, __unused uint value) {

}

void gpio_set_outover(__unused uint gpio, __unused uint value) {

}

void gpio_set_inover(__unused uint gpio, __unused uint value) {

}

void gpio_set_oeover(__unused uint gpio, __unused uint value) {

}

void gpio_set_input_hysteresis_enabled(__unused uint gpio, __unused bool enabled){

}

bool gpio_is_input_hysteresis_enabled(__unused uint gpio){
    return true;
}

void gpio_set_slew_rate(__unused uint gpio, __unused enum gpio_slew_rate slew){

}

enum gpio_slew_rate gpio_get_slew_rate(__unused uint gpio){
    return GPIO_SLEW_RATE_FAST;
}

void gpio_set_drive_strength(__unused uint gpio, __unused enum gpio_drive_strength drive){

}

enum gpio_drive_strength gpio_get_drive_strength(__unused uint gpio){
    return GPIO_DRIVE_STRENGTH_4MA;
}


void gpio_set_irq_enabled(__unused uint gpio, __unused uint32_t events, __unused bool enable) {

}

void gpio_acknowledge_irq(__unused uint gpio, __unused uint32_t events) {

}

void gpio_init(__unused uint gpio) {

}

PICO_WEAK_FUNCTION_DEF(gpio_get)

bool PICO_WEAK_FUNCTION_IMPL_NAME(gpio_get)(__unused uint gpio) {
    return 0;
}

uint32_t gpio_get_all(void) {
    return 0;
}

void gpio_set_mask(__unused uint32_t mask) {

}

void gpio_clr_mask(__unused uint32_t mask) {

}

void gpio_xor_mask(__unused uint32_t mask) {

}

void gpio_put_masked(__unused uint32_t mask, __unused uint32_t value) {

}

void gpio_put_all(__unused uint32_t value) {

}

void gpio_put(__unused uint gpio, __unused int value) {

}

void gpio_set_dir_out_masked(__unused uint32_t mask) {

}

void gpio_set_dir_in_masked(__unused uint32_t mask) {

}

void gpio_set_dir_masked(__unused uint32_t mask, __unused uint32_t value) {

}

void gpio_set_dir_all_bits(__unused uint32_t value) {

}

void gpio_set_dir(__unused uint gpio, __unused bool out) {

}

void gpio_debug_pins_init(void) {

}

void gpio_set_input_enabled(__unused uint gpio, __unused bool enable) {

}

void gpio_init_mask(__unused uint gpio_mask) {

}
