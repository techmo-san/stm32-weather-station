/**
 * @file led.h
 *
 * @brief User LED control using GPIO wrapper functions
 *
 * @author techmo-san
 * @date 7th December, 2026
 */

#ifndef INC_LED_H
#define INC_LED_H

/**
 * @brief Switch the user LED to ON
 *
 * @param None
 */
void led_on(void);

/**
 * @brief Switch the user LED to OFF
 *
 * @param None
 */
void led_off(void);

/**
 * @brief Toggle the user LED state
 *
 * @param None
 */
void led_toggle(void);

#endif // !INC_LED_H
