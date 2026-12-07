/*
 * @file gpio.c
 *
 * Section 7 Configure GPIO pins
 *
 * @author techmo-san
 * @date 7th December, 2026
 */

#include "gpio.h"
#include "mcu.h"

gpio_pin_s USER_LED = {
    .port = GPIOA,
    .pin_num = PIN_5,
    .pin_mode = OUTPUT,
    .pin_output_type = PUSH_PULL,
    .pin_output_speed = LOW_SPEED,
    .pin_resistor_type = NO_RESISTOR,
    .pin_alt_fn = AF_NONE,
};

/**
 * @brief Configure the GPIO pins based on the pin object struct
 *
 * @param pin Pointer to the gpio_pin_s struct object
 * @return None
 */
static void gpio_cfg_pin(gpio_pin_s *pin) {
  // Setup pin mode
  pin->port->MODER &= ~(3U << (2U * pin->pin_num));
  pin->port->MODER |= (pin->pin_mode) << (2U * pin->pin_num);

  // Setup pin output type
  pin->port->OTYPER &= ~(1U << pin->pin_num);
  pin->port->OTYPER |= pin->pin_output_type << pin->pin_num;

  // Setup pin output speed
  pin->port->OSPEEDR &= ~(3U << (2U * pin->pin_num));
  pin->port->OSPEEDR |= pin->pin_output_speed << (2U * pin->pin_num);

  // Setup pin resistor type
  pin->port->PUPDR &= ~(3U << (2U * pin->pin_num));
  pin->port->PUPDR |= pin->pin_resistor_type << (2U * pin->pin_num);

  // Setup pin alternate function
  if ((pin->pin_alt_fn != AF_NONE) && (pin->pin_mode == AF)) {
    // Setup alternate function for AFRL register
    if (pin->pin_num < PIN_8) {
      pin->port->AFR[0] &= ~(15U << (4U * pin->pin_num));
      pin->port->AFR[0] |= pin->pin_alt_fn << (4U * pin->pin_num);
    } else { // Setup for AFRH register
      pin->port->AFR[1] &= ~(15U << (4U * (pin->pin_num - 8U)));
      pin->port->AFR[1] |= pin->pin_alt_fn << (4U * (pin->pin_num - 8U));
    }
  }
}

/**
 * @brief Check configuration on the GPIO pins
 *
 * @param pin Pointer to the gpio_pin_s struct object
 * @return error_e Flag state
 */
static error_e gpio_pin_cfg_check(gpio_pin_s *pin) {
  uint16_t mode = (pin->port->MODER >> (2U * pin->pin_num)) & 3U;
  uint16_t output_type = (pin->port->OTYPER >> pin->pin_num) & 1U;
  uint16_t output_speed = (pin->port->OSPEEDR >> (2U * pin->pin_num)) & 3U;
  uint16_t resistor_type = (pin->port->PUPDR >> (2U * pin->pin_num)) & 3U;
  uint16_t alt_fn = AF_NONE;
  if (pin->pin_mode == AF) {
    if (pin->pin_num < PIN_8) {
      alt_fn = (pin->port->AFR[0] >> (4U * pin->pin_num)) & 15U;
    } else {
      alt_fn = (pin->port->AFR[1] >> (4U * (pin->pin_num - 8U))) & 15U;
    }
  }

  if (mode != pin->pin_mode) {
    return ERR_FAIL_GPIO;
  }

  if (output_type != pin->pin_output_type) {
    return ERR_FAIL_GPIO;
  }

  if (output_speed != pin->pin_output_speed) {
    return ERR_FAIL_GPIO;
  }

  if (resistor_type != pin->pin_resistor_type) {
    return ERR_FAIL_GPIO;
  }

  if (alt_fn != pin->pin_alt_fn) {
    return ERR_FAIL_GPIO;
  }

  return ERR_OK;
}

error_e gpio_init(void) {
  // Enable the GPIO clock
  RCC->AHB1ENR |= (1U << RCC_AHB1ENR_GPIOAEN_Pos);

  // Configure the pins
  gpio_cfg_pin(&USER_LED);
  error_e ret = gpio_pin_cfg_check(&USER_LED);

  if (ret != ERR_OK) {
    return ret;
  }

  return ERR_OK;
}

void gpio_pin_set(gpio_pin_s *pin) {
  pin->port->BSRR |= (1U << pin->pin_num);
}

void gpio_pin_reset(gpio_pin_s *pin) {
  pin->port->BSRR |= (1U << (16U + pin->pin_num));
}

pin_state_e gpio_pin_read_state(gpio_pin_s *pin) {
  pin_state_e pin_state = pin->port->IDR & (1U << pin->pin_num);
  if (pin_state == 0) {
    return PIN_RESET;
  }

  return PIN_SET;
}
