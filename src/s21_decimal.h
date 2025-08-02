#ifndef SRC_S21_DECIMAL_H_
#define SRC_S21_DECIMAL_H_

#include <stdint.h>

#include <float.h>
#include <limits.h>
#include <math.h>
#include <stddef.h>

typedef struct {
  int bits[4];
} s21_decimal;
int get_sign(const s21_decimal *value);
void set_sign(s21_decimal *value, int sign);
int get_scale(const s21_decimal *value);
void set_scale(s21_decimal *value, int scale);
void clear_service_bits(s21_decimal *value);
int is_zero(s21_decimal value);
void decimal_zero(s21_decimal *value);
int get_bit(const s21_decimal *value, int bit_position);
void set_bit(s21_decimal *value, int bit_position, int bit_value);
int s21_shift_left(s21_decimal *value);
int s21_shift_right(s21_decimal *value);
int s21_compare_abs(s21_decimal value_1, s21_decimal value_2);
int s21_mul_by_ten(s21_decimal *value);
void s21_normalize(s21_decimal *value_1, s21_decimal *value_2);
int s21_bank_round(s21_decimal value, s21_decimal *result);
int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
int s21_from_decimal_to_float(s21_decimal src, float *dst);

#endif