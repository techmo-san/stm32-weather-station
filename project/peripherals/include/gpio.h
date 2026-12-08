/*
 * @file gpio.h
 *
 * Section 7 Configure GPIO pins for user LED and alternate functions
 *
 * @author techmo-san
 * @date 7th December, 2026
 */

#ifndef INC_GPIO_H
#define INC_GPIO_H

#include "error.h"
#include "mcu.h"

/**
 * Enum for 16 pins
 */
typedef enum {
  PIN_0 = 0,
  PIN_1,
  PIN_2,
  PIN_3,
  PIN_4,
  PIN_5,
  PIN_6,
  PIN_7,
  PIN_8,
  PIN_9,
  PIN_10,
  PIN_11,
  PIN_12,
  PIN_13,
  PIN_14,
  PIN_15,
} pin_num_e;

/**
 * Enum for pin state
 */
typedef enum {
  PIN_RESET = 0,
  PIN_SET,
} pin_state_e;

/**
 * Enum for pin mode
 */
typedef enum {
  INPUT = 0,
  OUTPUT,
  AF,
  ANALOG,
} port_mode_e;

/**
 * Enum for pin output type
 */
typedef enum {
  PUSH_PULL = 0,
  OPEN_DRAIN,
} port_output_type_e;

/**
 * Enum for pin output speed
 */
typedef enum {
  LOW_SPEED = 0,
  MED_SPEED,
  FAST_SPEED,
  HIGH_SPEED,
} port_output_speed_e;

/**
 * Enum for resistor type
 */
typedef enum {
  NO_RESISTOR = 0,
  PULL_UP,
  PULL_DOWN,
} port_resistor_type_e;

/**
 * Enum for alternate function type
 */
typedef enum {
  AF_0 = 0,
  AF_1,
  AF_2,
  AF_3,
  AF_4,
  AF_5,
  AF_6,
  AF_7,
  AF_8,
  AF_9,
  AF_10,
  AF_11,
  AF_12,
  AF_13,
  AF_14,
  AF_15,
  AF_NONE,
} port_alt_fn;

/**
 * struct to create GPIO pin object
 */
typedef struct {
  GPIO_TypeDef *port;
  pin_num_e pin_num;
  port_mode_e pin_mode;
  port_output_type_e pin_output_type;
  port_output_speed_e pin_output_speed;
  port_resistor_type_e pin_resistor_type;
  port_alt_fn pin_alt_fn;
} gpio_pin_s;

// Used inside 'gpio.c' & 'led.c' for toggling, on & off
extern gpio_pin_s USER_LED;

/**
 * @brief Entry point for GPIO configuration
 *
 * Enable the GPIO clock and configure the pins.
 *
 * @param None
 */
error_e gpio_init(void);

/**
 * @brief Set the GPIO pin to HIGH
 *
 * @param pin Pin struct object defined in the 'gpio.h' header file
 */
void gpio_pin_set(gpio_pin_s *pin);

/**
 * @brief Set the GPIO pin to LOW or RESET pin
 *
 * @param pin Pin struct object defined in the 'gpio.h' header file
 */
void gpio_pin_reset(gpio_pin_s *pin);

/**
 * @brief Read GPIO pin state
 *
 * @param pin Pin struct object defined in the 'gpio.h' header file
 */
pin_state_e gpio_pin_read_state(gpio_pin_s *pin);

#endif // !INC_GPIO_H
