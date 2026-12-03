#include "led.h"
#include "gpio.h"

void led_on(void) {
  gpio_pin_set(&USER_LED);
}

void led_off(void) {
  gpio_pin_reset(&USER_LED);
}

void led_toggle(void) {
  if (gpio_pin_read_state(&USER_LED) == PIN_RESET) {
    led_on();
  } else {
    led_off();
  }
}
