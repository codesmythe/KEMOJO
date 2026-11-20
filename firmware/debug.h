#ifndef DEBUG_H
#define DEBUG_H

#if DEBUG

#include <stdint.h>

#define PS2_TEST_DATA_PIN     8  // ATMEGA PIN 14, GPIO B0
#define PS2_TEST_CLK_PIN      9  // ATMEGA PIN 15, GPIO B1
#define PS2_TEST_CS_PIN      10  // ATMEGA PIN 16, GPIO B2
#define PS2_TEST_TRIGGER_PIN 11  // ATMEGA PIN 17, GPIO B3
#define PS2_TEST_INTR_PIN    12  // ATMEGA PIN 18, GPIO B4
#define PS2_TEST_PIN         13  // ATMEGA PIN 19, GPIO B5

void ps2_write_debug_byte(int clk_pin, int data_pin, uint8_t data);

void show_scan_code(uint8_t code);
void show_st_scan_code(uint8_t code);
void show_key(uint8_t code, uint8_t extended, uint8_t brk);

void setup_debug();
void pulse_pin(int pin);
#endif


#endif