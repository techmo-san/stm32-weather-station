/*
 * @file error.h
 *
 * Error codes for logic failure during peripheral initialisation
 */

#ifndef ERROR_H
#define ERROR_H

typedef enum {
  ERR_OK = 0,
  ERR_FAIL_RCC,
  ERR_FAIL_FLASH,
  ERR_FAIL_GPIO,
} error_e;

#endif // !ERROR_H
