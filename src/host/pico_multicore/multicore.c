/*
 * Copyright (c) 2020 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "pico/multicore.h"

#include <pthread.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#define FIFO_DEPTH 16

typedef struct {
    uint32_t buf[FIFO_DEPTH];
    int head, tail, count;
    pthread_mutex_t mu;
    pthread_cond_t cv;
} host_fifo_t;

static host_fifo_t s_fifo_0to1;
static host_fifo_t s_fifo_1to0;
static pthread_t s_core1_thread;
static bool s_core1_running = false;
static void (*s_core1_entry)(void) = NULL;

static void fifo_init(host_fifo_t *f) {
    f->head = f->tail = f->count = 0;
    pthread_mutex_init(&f->mu, NULL);
    pthread_cond_init(&f->cv, NULL);
}

static void fifo_push(host_fifo_t *f, uint32_t v) {
    pthread_mutex_lock(&f->mu);
    while (f->count >= FIFO_DEPTH)
        pthread_cond_wait(&f->cv, &f->mu);
    f->buf[f->tail] = v;
    f->tail = (f->tail + 1) % FIFO_DEPTH;
    f->count++;
    pthread_cond_broadcast(&f->cv);
    pthread_mutex_unlock(&f->mu);
}

static uint32_t fifo_pop(host_fifo_t *f) {
    pthread_mutex_lock(&f->mu);
    while (f->count == 0)
        pthread_cond_wait(&f->cv, &f->mu);
    uint32_t v = f->buf[f->head];
    f->head = (f->head + 1) % FIFO_DEPTH;
    f->count--;
    pthread_cond_broadcast(&f->cv);
    pthread_mutex_unlock(&f->mu);
    return v;
}

static bool fifo_readable(host_fifo_t *f) {
    pthread_mutex_lock(&f->mu);
    bool r = f->count > 0;
    pthread_mutex_unlock(&f->mu);
    return r;
}

static bool on_core1(void) {
    return s_core1_running && pthread_equal(pthread_self(), s_core1_thread);
}

static void *core1_thread_func(void *arg) {
    (void)arg;
    s_core1_entry();
    return NULL;
}

void multicore_reset_core1(void) {
    if (s_core1_running) {
        pthread_join(s_core1_thread, NULL);
        s_core1_running = false;
    }
}

void multicore_launch_core1(void (*entry)(void)) {
    fifo_init(&s_fifo_0to1);
    fifo_init(&s_fifo_1to0);
    s_core1_entry = entry;
    s_core1_running = true;
    pthread_create(&s_core1_thread, NULL, core1_thread_func, NULL);
}

void multicore_launch_core1_with_stack(void (*entry)(void), __unused uint32_t *stack_bottom, __unused size_t stack_size_bytes) {
    multicore_launch_core1(entry);
}

void multicore_launch_core1_raw(void (*entry)(void), __unused uint32_t *sp, __unused uint32_t vector_table) {
    multicore_launch_core1(entry);
}

void multicore_fifo_push_blocking(uint32_t data) {
    fifo_push(on_core1() ? &s_fifo_1to0 : &s_fifo_0to1, data);
}

bool multicore_fifo_push_timeout_us(uint32_t data, __unused uint64_t timeout_us) {
    multicore_fifo_push_blocking(data);
    return true;
}

uint32_t multicore_fifo_pop_blocking(void) {
    return fifo_pop(on_core1() ? &s_fifo_0to1 : &s_fifo_1to0);
}

bool multicore_fifo_pop_timeout_us(__unused uint64_t timeout_us, uint32_t *out) {
    *out = multicore_fifo_pop_blocking();
    return true;
}

bool multicore_fifo_rvalid(void) {
    return fifo_readable(on_core1() ? &s_fifo_0to1 : &s_fifo_1to0);
}

bool multicore_fifo_wready(void) { return true; }

void multicore_fifo_drain(void) {}
void multicore_fifo_clear_irq(void) {}
uint32_t multicore_fifo_get_status(void) { return 0; }

void multicore_lockout_victim_init(void) {}
bool multicore_lockout_start_timeout_us(__unused uint64_t timeout_us) { return true; }
void multicore_lockout_start_blocking(void) {}
bool multicore_lockout_end_timeout_us(__unused uint64_t timeout_us) { return true; }
void multicore_lockout_end_blocking(void) {}
