/*
 * @file tim.h
 *
 * Header file for timer driver
 *
 * @author techmo-san
 * @date 8th December, 2026
 */

#ifndef INC_TIM_H
#define INC_TIM_H

#define PSC (44999U)     // Prescaler value for timer count generation
#define TIM2_ARR (1999U) // Counter value for timer to count to

void tim_2_init(void);

#endif // !INC_TIM_H
