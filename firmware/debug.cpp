
#include "config.h"

#if DEBUG

#include <stdint.h>
#include "Arduino.h"

PROGMEM constexpr char key_press_msg[] = "    Key pressed: ";
PROGMEM constexpr char key_release_msg[] = "    Key released: ";
PROGMEM constexpr char scan_code_msg[] = "Scan code: 0x";
PROGMEM constexpr char st_scan_code_msg[] = "    Atari ST Scan Code: 0x";

#include "scan_code_debug_maps_flash.c"

static void print_hex_byte(uint8_t value)
{
    uint8_t upper = (value >> 4) & 0xF, lower = value & 0xF;
    Serial.write(upper < 10 ? upper + '0' : upper + 'A' - 10);
    Serial.write(lower < 10 ? lower + '0' : lower + 'A' - 10);
}

void show_scan_code(uint8_t code)
{
    Serial.print(reinterpret_cast<const __FlashStringHelper *>(scan_code_msg));
    print_hex_byte(code);
    Serial.println("");
}

void show_st_scan_code(uint8_t code)
{
    Serial.print(reinterpret_cast<const __FlashStringHelper *>(st_scan_code_msg));
    print_hex_byte(code);
    Serial.println("");
}

void show_key(uint8_t code, uint8_t extended, uint8_t brk)
{
    char key[20];
    if (extended) strcpy_P(key, reinterpret_cast<const char *>(pgm_read_word(&extended_ps2_make_code_map_flash[code])));
    else strcpy_P(key, reinterpret_cast<const char *>(pgm_read_word(&ps2_make_code_map_flash[code])));
    if (brk) Serial.print(reinterpret_cast<const __FlashStringHelper *>(key_release_msg));
    else Serial.print(reinterpret_cast<const __FlashStringHelper *>(key_press_msg));

    Serial.print(key);
    Serial.print("   --->   ");
}

void setup_debug()
{
    // Setup the test pin an output.
    pinMode(PS2_TEST_TRIGGER_PIN, OUTPUT);
    pinMode(PS2_TEST_CS_PIN, OUTPUT);
    pinMode(PS2_TEST_PIN, OUTPUT);
    digitalWrite(PS2_TEST_CS_PIN, HIGH);
    digitalWrite(PS2_TEST_TRIGGER_PIN, HIGH);
    digitalWrite(PS2_TEST_PIN, HIGH);
}

void pulse_pin(int pin)
{
    digitalWrite(pin, 1);
    digitalWrite(pin, 0);
    digitalWrite(pin, 1);
}

#endif