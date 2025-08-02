#ifndef SRC_S21_DECIMAL_H_
#define SRC_S21_DECIMAL_H_

#include <stdint.h>
#include <stdio.h>
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stddef.h>

typedef struct {
  unsigned int bits[4];
} s21_decimal;

//service functions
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

//arithmetics
int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

//compare
int s21_is_less(s21_decimal, s21_decimal);
int s21_is_less_or_equal(s21_decimal, s21_decimal);
int s21_is_greater(s21_decimal, s21_decimal);
int s21_is_greater_or_equal(s21_decimal, s21_decimal);
int s21_is_equal(s21_decimal, s21_decimal);
int s21_is_not_equal(s21_decimal, s21_decimal);

//converters
int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_from_float_to_decimal(float src, s21_decimal *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
int s21_from_decimal_to_float(s21_decimal src, float *dst);

//additional_funcs
int s21_floor(s21_decimal value, s21_decimal *result);
int s21_round(s21_decimal value, s21_decimal *result);
int s21_truncate(s21_decimal value, s21_decimal *result);
int s21_negate(s21_decimal value, s21_decimal *result);
#endif

