#include <check.h>
#include <limits.h>

#include "s21_decimal.h"

static s21_decimal make_dec_int(int val, int scale) {
  s21_decimal d = {{0,0,0,0}};
  decimal_zero(&d);
  unsigned int mag = (val < 0) ? (unsigned int)(-1LL * (long long)val) : (unsigned int)val;
  d.bits[0] = (int)mag;
  set_scale(&d, scale);
  if (val < 0) set_sign(&d, 1);
  return d;
}

// ===== ТЕСТЫ ДЛЯ ФУНКЦИЙ СРАВНЕНИЯ =====
START_TEST(test_compare_equal_zeros) {
  s21_decimal a = make_dec_int(0, 0);
  s21_decimal b = make_dec_int(0, 5); // +0.00000
  set_sign(&b, 1); // -0.00000
  ck_assert_int_eq(s21_is_equal(a, b), 1);
  ck_assert_int_eq(s21_is_not_equal(a, b), 0);
  ck_assert_int_eq(s21_is_greater(a, b), 0);
  ck_assert_int_eq(s21_is_less(a, b), 0);
  ck_assert_int_eq(s21_is_less_or_equal(a, b), 1);
  ck_assert_int_eq(s21_is_greater_or_equal(a, b), 1);
}
END_TEST

START_TEST(test_compare_simple_signs) {
  s21_decimal a = make_dec_int(1, 0);
  s21_decimal b = make_dec_int(-1, 0);
  ck_assert_int_eq(s21_is_greater(a, b), 1);
  ck_assert_int_eq(s21_is_less(b, a), 1);
  ck_assert_int_eq(s21_is_not_equal(a, b), 1);
}
END_TEST

START_TEST(test_compare_scale_normalization_equal) {
  s21_decimal a = make_dec_int(123, 2);   // 1.23
  s21_decimal b = make_dec_int(1230, 3);  // 1.230
  ck_assert_int_eq(s21_is_equal(a, b), 1);
  ck_assert_int_eq(s21_is_less(a, b), 0);
  ck_assert_int_eq(s21_is_greater(a, b), 0);
}
END_TEST

START_TEST(test_compare_scale_normalization_order) {
  s21_decimal a = make_dec_int(456, 2);   // 4.56
  s21_decimal b = make_dec_int(4559, 3);  // 4.559
  ck_assert_int_eq(s21_is_greater(a, b), 1);
  ck_assert_int_eq(s21_is_less(b, a), 1);
  ck_assert_int_eq(s21_is_not_equal(a, b), 1);
}
END_TEST

START_TEST(test_compare_negatives_order) {
  s21_decimal a = make_dec_int(-3, 0);
  s21_decimal b = make_dec_int(-2, 0);
  ck_assert_int_eq(s21_is_less(a, b), 1);   // -3 < -2
  ck_assert_int_eq(s21_is_greater(b, a), 1);
}
END_TEST

START_TEST(test_compare_mixed_scale_sign) {
  s21_decimal a = make_dec_int(-150, 2);   // -1.50
  s21_decimal b = make_dec_int(-1499, 3);  // -1.499
  ck_assert_int_eq(s21_is_less(a, b), 1);   // -1.50 < -1.499
}
END_TEST



START_TEST(test_s21_compare_abs) {
   s21_decimal a = {{10, 0, 0, 0}};
   s21_decimal b = {{5, 0, 0, 0}};
}
@@ -82,9 +149,10 @@ START_TEST(test_s21_compare_abs) {
   set_sign(&c, 1);
   ck_assert_int_eq(s21_compare_abs(a, c), 0);
   set_scale(&a, 1);
  s21_decimal b_scaled = b;
  s21_mul_by_ten(&b_scaled);
  set_scale(&b_scaled, 1);
  // Сконструируем эквивалентное значение через масштабирование: 1 -> 10 (scale=1)
  s21_decimal b_scaled = {{1, 0, 0, 0}};  // 1
  s21_mul_by_ten(&b_scaled);              // 10
  set_scale(&b_scaled, 1);                // 1.0
   ck_assert_int_eq(s21_compare_abs(a, b_scaled), 0);
 }
 END_TEST

 static Suite *s21_decimal_suite(void) {
   tcase_add_test(tc_core, test_is_zero_and_decimal_zero);
   tcase_add_test(tc_core, test_get_set_bit);
   tcase_add_test(tc_core, test_shifts);
  // Тесты сравнения
  tcase_add_test(tc_core, test_compare_equal_zeros);
  tcase_add_test(tc_core, test_compare_simple_signs);
  tcase_add_test(tc_core, test_compare_scale_normalization_equal);
  tcase_add_test(tc_core, test_compare_scale_normalization_order);
  tcase_add_test(tc_core, test_compare_negatives_order);
  tcase_add_test(tc_core, test_compare_mixed_scale_sign);
  // Служебные и вспомогательные
   tcase_add_test(tc_core, test_s21_compare_abs);
   tcase_add_test(tc_core, test_s21_mul_by_ten);
   tcase_add_test(tc_core, test_s21_normalize);
@@ -178,4 +254,4 @@ int main(void) {
   int number_failed = srunner_ntests_failed(sr);
   srunner_free(sr);
   return (number_failed == 0) ? 0 : 1;
-}
\ No newline at end of file
  Suite *s = suite_create("s21_decimal");
  
  // Основные тесты
  TCase *tc_core = tcase_create("core");
  tcase_add_test(tc_core, test_get_set_sign);
  tcase_add_test(tc_core, test_get_set_scale);
  tcase_add_test(tc_core, test_clear_service_bits);
  tcase_add_test(tc_core, test_is_zero_and_decimal_zero);
  tcase_add_test(tc_core, test_get_set_bit);
  tcase_add_test(tc_core, test_shifts);
  tcase_add_test(tc_core, test_s21_compare_abs);
  tcase_add_test(tc_core, test_s21_mul_by_ten);
  tcase_add_test(tc_core, test_s21_normalize);
  tcase_add_test(tc_core, test_s21_bank_round);
  tcase_add_test(tc_core, test_conversions);
  suite_add_tcase(s, tc_core);
  
  // Тесты арифметических операций
  TCase *tc_arithmetic = tcase_create("arithmetic");
  
  // Тесты сложения
  tcase_add_test(tc_arithmetic, test_s21_add_simple);
  tcase_add_test(tc_arithmetic, test_s21_add_negative);
  tcase_add_test(tc_arithmetic, test_s21_add_zero);
  tcase_add_test(tc_arithmetic, test_s21_add_overflow);
  tcase_add_test(tc_arithmetic, test_s21_add_null_result);
  
  // Тесты вычитания
  tcase_add_test(tc_arithmetic, test_s21_sub_simple);
  tcase_add_test(tc_arithmetic, test_s21_sub_negative_result);
  tcase_add_test(tc_arithmetic, test_s21_sub_zero);
  tcase_add_test(tc_arithmetic, test_s21_sub_equal_numbers);
  
  // Тесты умножения
  tcase_add_test(tc_arithmetic, test_s21_mul_simple);
  tcase_add_test(tc_arithmetic, test_s21_mul_negative);
  tcase_add_test(tc_arithmetic, test_s21_mul_zero);
  tcase_add_test(tc_arithmetic, test_s21_mul_overflow);
  tcase_add_test(tc_arithmetic, test_s21_mul_null_result);
  
  // Тесты деления
  tcase_add_test(tc_arithmetic, test_s21_div_simple);
  tcase_add_test(tc_arithmetic, test_s21_div_negative);
  tcase_add_test(tc_arithmetic, test_s21_div_zero_dividend);
  tcase_add_test(tc_arithmetic, test_s21_div_by_zero);
  tcase_add_test(tc_arithmetic, test_s21_div_null_result);
  
  // Тесты с масштабами
  tcase_add_test(tc_arithmetic, test_arithmetic_with_scale);
  
  // Тесты вспомогательных функций
  tcase_add_test(tc_arithmetic, test_s21_add_abs);
  tcase_add_test(tc_arithmetic, test_s21_sub_abs);
  tcase_add_test(tc_arithmetic, test_s21_mul_abs);
  tcase_add_test(tc_arithmetic, test_s21_div_abs);
  tcase_add_test(tc_arithmetic, test_s21_is_divisor_zero);
  tcase_add_test(tc_arithmetic, test_s21_check_small_result);
  
  // Граничные тесты
  tcase_add_test(tc_arithmetic, test_arithmetic_edge_cases);
  
  suite_add_tcase(s, tc_arithmetic);
  
  return s;
}


START_TEST(test_get_set_sign) {
  s21_decimal v = {{0, 0, 0, 0}};
  ck_assert_int_eq(get_sign(&v), 0);
  set_sign(&v, 1);
  ck_assert_int_eq(get_sign(&v), 1);
  set_sign(&v, 0);
  ck_assert_int_eq(get_sign(&v), 0);
}
END_TEST

START_TEST(test_get_set_scale) {
  s21_decimal v = {{0, 0, 0, 0}};
  ck_assert_int_eq(get_scale(&v), 0);
  set_scale(&v, 10);
  ck_assert_int_eq(get_scale(&v), 10);
  set_scale(&v, -5);
  ck_assert_int_eq(get_scale(&v), 0);
  set_scale(&v, 100);
  ck_assert_int_eq(get_scale(&v), 28);
}
END_TEST

START_TEST(test_clear_service_bits) {
  s21_decimal v = {{0, 0, 0, 0}};
  v.bits[3] = 0xFFFFFFFF;
  set_scale(&v, 5);
  set_sign(&v, 1);
  clear_service_bits(&v);
  ck_assert_int_eq((v.bits[3] & ~0x80FF0000), 0);
  ck_assert_int_eq(get_scale(&v), 5);
  ck_assert_int_eq(get_sign(&v), 1);
}
END_TEST

START_TEST(test_is_zero_and_decimal_zero) {
  s21_decimal v = {{1, 0, 0, 0}};
  ck_assert_int_eq(is_zero(v), 0);
  decimal_zero(&v);
  ck_assert_int_eq(is_zero(v), 1);
  ck_assert_int_eq(get_scale(&v), 0);
  ck_assert_int_eq(get_sign(&v), 0);
}
END_TEST

START_TEST(test_get_set_bit) {
  s21_decimal v = {{0, 0, 0, 0}};
  set_bit(&v, 0, 1);
  ck_assert_int_eq(get_bit(&v, 0), 1);
  set_bit(&v, 0, 0);
  ck_assert_int_eq(get_bit(&v, 0), 0);
  set_bit(&v, 33, 1);
  ck_assert_int_eq(get_bit(&v, 33), 1);
}
END_TEST

START_TEST(test_shifts) {
  s21_decimal v = {{1, 0, 0, 0}};
  int overflow = s21_shift_left(&v);
  ck_assert_int_eq(overflow, 0);
  ck_assert_int_eq(v.bits[0], 2);
  int lost = s21_shift_right(&v);
  ck_assert_int_eq(lost, 0);
  ck_assert_int_eq(v.bits[0], 1);
  v.bits[2] = 0x80000000;
  overflow = s21_shift_left(&v);
  ck_assert_int_eq(overflow, 1);
}
END_TEST

START_TEST(test_s21_compare_abs) {
  s21_decimal a = {{10, 0, 0, 0}};
  s21_decimal b = {{5, 0, 0, 0}};
  ck_assert_int_eq(s21_compare_abs(a, b), 1);
  ck_assert_int_eq(s21_compare_abs(b, a), -1);
  s21_decimal c = {{10, 0, 0, 0}};
  ck_assert_int_eq(s21_compare_abs(a, c), 0);
  set_sign(&c, 1);
  ck_assert_int_eq(s21_compare_abs(a, c), 0);
  set_scale(&a, 1);
  s21_decimal b_scaled = b;
  s21_mul_by_ten(&b_scaled);
  set_scale(&b_scaled, 1);
  ck_assert_int_eq(s21_compare_abs(a, b_scaled), 0);
}
END_TEST

START_TEST(test_s21_mul_by_ten) {
  s21_decimal v = {{1, 0, 0, 0}};
  int err = s21_mul_by_ten(&v);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(v.bits[0], 10);
  v.bits[0] = 0xFFFFFFFF;
  v.bits[1] = 0xFFFFFFFF;
  v.bits[2] = 0xFFFFFFFF;
  err = s21_mul_by_ten(&v);
  ck_assert_int_eq(err, 1);
}
END_TEST

START_TEST(test_s21_normalize) {
  s21_decimal a = {{1, 0, 0, 0}};
  set_scale(&a, 0);
  s21_decimal b = {{2, 0, 0, 0}};
  set_scale(&b, 2);
  s21_normalize(&a, &b);
  ck_assert_int_eq(get_scale(&a), get_scale(&b));
}
END_TEST

START_TEST(test_s21_bank_round) {
  s21_decimal v;
  decimal_zero(&v);
  v.bits[0] = 25;
  set_scale(&v, 1);
  s21_decimal out;
  int err = s21_bank_round(v, &out);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(out.bits[0], 2);
  ck_assert_int_eq(get_scale(&out), 0);
  v.bits[0] = 35;
  set_scale(&v, 1);
  err = s21_bank_round(v, &out);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(out.bits[0], 4);
  v.bits[0] = 25;
  set_scale(&v, 1);
  set_sign(&v, 1);
  err = s21_bank_round(v, &out);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(out.bits[0], 2);
  ck_assert_int_eq(get_sign(&out), 1);
}
END_TEST

START_TEST(test_conversions) {
  s21_decimal v;
  int err = s21_from_int_to_decimal(-123, &v);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(v.bits[0], 123);
  ck_assert_int_eq(get_sign(&v), 1);
  int out_int;
  err = s21_from_decimal_to_int(v, &out_int);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(out_int, -123);
  float out_float;
  err = s21_from_decimal_to_float(v, &out_float);
  ck_assert_int_eq(err, 0);
  ck_assert_float_eq_tol(out_float, -123.0f, 1e-6f);
}
END_TEST

// ==================== ARITHMETIC TESTS ====================

// Тесты для s21_add
START_TEST(test_s21_add_simple) {
    s21_decimal a, b, result;
    
    // Тест: 123 + 456 = 579
    s21_from_int_to_decimal(123, &a);
    s21_from_int_to_decimal(456, &b);
    int status = s21_add(a, b, &result);
    int result_int;
    s21_from_decimal_to_int(result, &result_int);
    
    ck_assert_int_eq(status, S21_ARITHMETIC_OK);
    ck_assert_int_eq(result_int, 579);
}
END_TEST

START_TEST(test_s21_add_negative) {
    s21_decimal a, b, result;
    
    // Тест: -123 + 456 = 333
    s21_from_int_to_decimal(-123, &a);
    s21_from_int_to_decimal(456, &b);
    int status = s21_add(a, b, &result);
    int result_int;
    s21_from_decimal_to_int(result, &result_int);
    
    ck_assert_int_eq(status, S21_ARITHMETIC_OK);
    ck_assert_int_eq(result_int, 333);
}
END_TEST

START_TEST(test_s21_add_zero) {
    s21_decimal a, b, result;
    
    // Тест: 123 + 0 = 123
    s21_from_int_to_decimal(123, &a);
    decimal_zero(&b);
    int status = s21_add(a, b, &result);
    int result_int;
    s21_from_decimal_to_int(result, &result_int);
    
    ck_assert_int_eq(status, S21_ARITHMETIC_OK);
    ck_assert_int_eq(result_int, 123);
}
END_TEST

START_TEST(test_s21_add_overflow) {
    s21_decimal a, b, result;
    
    // Создаем максимальные значения для переполнения
    a.bits[0] = 0xFFFFFFFF;
    a.bits[1] = 0xFFFFFFFF;
    a.bits[2] = 0xFFFFFFFF;
    a.bits[3] = 0;
    
    b.bits[0] = 1;
    b.bits[1] = 0;
    b.bits[2] = 0;
    b.bits[3] = 0;
    
    int status = s21_add(a, b, &result);
    ck_assert_int_eq(status, S21_ARITHMETIC_BIG);
}
END_TEST

START_TEST(test_s21_add_null_result) {
    s21_decimal a, b;
    s21_from_int_to_decimal(123, &a);
    s21_from_int_to_decimal(456, &b);
    
    int status = s21_add(a, b, NULL);
    ck_assert_int_eq(status, S21_ARITHMETIC_BAD_INPUT);
}
END_TEST

// Тесты для s21_sub
START_TEST(test_s21_sub_simple) {
    s21_decimal a, b, result;
    
    // Тест: 456 - 123 = 333
    s21_from_int_to_decimal(456, &a);
    s21_from_int_to_decimal(123, &b);
    int status = s21_sub(a, b, &result);
    int result_int;
    s21_from_decimal_to_int(result, &result_int);
    
    ck_assert_int_eq(status, S21_ARITHMETIC_OK);
    ck_assert_int_eq(result_int, 333);
}
END_TEST

START_TEST(test_s21_sub_negative_result) {
    s21_decimal a, b, result;
    
    // Тест: 123 - 456 = -333
    s21_from_int_to_decimal(123, &a);
    s21_from_int_to_decimal(456, &b);
    int status = s21_sub(a, b, &result);
    int result_int;
    s21_from_decimal_to_int(result, &result_int);
    
    ck_assert_int_eq(status, S21_ARITHMETIC_OK);
    ck_assert_int_eq(result_int, -333);
}
END_TEST

START_TEST(test_s21_sub_zero) {
    s21_decimal a, b, result;
    
    // Тест: 0 - 123 = -123
    decimal_zero(&a);
    s21_from_int_to_decimal(123, &b);
    int status = s21_sub(a, b, &result);
    int result_int;
    s21_from_decimal_to_int(result, &result_int);
    
    ck_assert_int_eq(status, S21_ARITHMETIC_OK);
    ck_assert_int_eq(result_int, -123);
}
END_TEST

START_TEST(test_s21_sub_equal_numbers) {
    s21_decimal a, b, result;
    
    // Тест: 123 - 123 = 0
    s21_from_int_to_decimal(123, &a);
    s21_from_int_to_decimal(123, &b);
    int status = s21_sub(a, b, &result);
    
    ck_assert_int_eq(status, S21_ARITHMETIC_OK);
    ck_assert_int_eq(is_zero(result), 1);
}
END_TEST

// Тесты для s21_mul
START_TEST(test_s21_mul_simple) {
    s21_decimal a, b, result;
    
    // Тест: 12 * 13 = 156
    s21_from_int_to_decimal(12, &a);
    s21_from_int_to_decimal(13, &b);
    int status = s21_mul(a, b, &result);
    int result_int;
    s21_from_decimal_to_int(result, &result_int);
    
    ck_assert_int_eq(status, S21_ARITHMETIC_OK);
    ck_assert_int_eq(result_int, 156);
}
END_TEST

START_TEST(test_s21_mul_negative) {
    s21_decimal a, b, result;
    
    // Тест: -12 * 13 = -156
    s21_from_int_to_decimal(-12, &a);
    s21_from_int_to_decimal(13, &b);
    int status = s21_mul(a, b, &result);
    int result_int;
    s21_from_decimal_to_int(result, &result_int);
    
    ck_assert_int_eq(status, S21_ARITHMETIC_OK);
    ck_assert_int_eq(result_int, -156);
}
END_TEST

START_TEST(test_s21_mul_zero) {
    s21_decimal a, b, result;
    
    // Тест: 123 * 0 = 0
    s21_from_int_to_decimal(123, &a);
    decimal_zero(&b);
    int status = s21_mul(a, b, &result);
    
    ck_assert_int_eq(status, S21_ARITHMETIC_OK);
    ck_assert_int_eq(is_zero(result), 1);
}
END_TEST

START_TEST(test_s21_mul_overflow) {
    s21_decimal a, b, result;
    
    // Создаем большие значения для переполнения
    a.bits[0] = 0xFFFFFFFF;
    a.bits[1] = 0xFFFFFFFF;
    a.bits[2] = 0x7FFFFFFF;
    a.bits[3] = 0;
    
    s21_from_int_to_decimal(2, &b);
    
    int status = s21_mul(a, b, &result);
    ck_assert_int_eq(status, S21_ARITHMETIC_BIG);
}
END_TEST

START_TEST(test_s21_mul_null_result) {
    s21_decimal a, b;
    s21_from_int_to_decimal(12, &a);
    s21_from_int_to_decimal(13, &b);
    
    int status = s21_mul(a, b, NULL);
    ck_assert_int_eq(status, S21_ARITHMETIC_BAD_INPUT);
}
END_TEST

// Тесты для s21_div
START_TEST(test_s21_div_simple) {
    s21_decimal a, b, result;
    
    // Тест: 156 / 12 = 13
    s21_from_int_to_decimal(156, &a);
    s21_from_int_to_decimal(12, &b);
    int status = s21_div(a, b, &result);
    int result_int;
    s21_from_decimal_to_int(result, &result_int);
    
    ck_assert_int_eq(status, S21_ARITHMETIC_OK);
    ck_assert_int_eq(result_int, 13);
}
END_TEST

START_TEST(test_s21_div_negative) {
    s21_decimal a, b, result;
    
    // Тест: -156 / 12 = -13
    s21_from_int_to_decimal(-156, &a);
    s21_from_int_to_decimal(12, &b);
    int status = s21_div(a, b, &result);
    int result_int;
    s21_from_decimal_to_int(result, &result_int);
    
    ck_assert_int_eq(status, S21_ARITHMETIC_OK);
    ck_assert_int_eq(result_int, -13);
}
END_TEST

START_TEST(test_s21_div_zero_dividend) {
    s21_decimal a, b, result;
    
    // Тест: 0 / 123 = 0
    decimal_zero(&a);
    s21_from_int_to_decimal(123, &b);
    int status = s21_div(a, b, &result);
    
    ck_assert_int_eq(status, S21_ARITHMETIC_OK);
    ck_assert_int_eq(is_zero(result), 1);
}
END_TEST

START_TEST(test_s21_div_by_zero) {
    s21_decimal a, b, result;
    
    // Тест: 123 / 0 = ERROR
    s21_from_int_to_decimal(123, &a);
    decimal_zero(&b);
    int status = s21_div(a, b, &result);
    
    ck_assert_int_eq(status, S21_ARITHMETIC_DIV_BY_ZERO);
}
END_TEST

START_TEST(test_s21_div_null_result) {
    s21_decimal a, b;
    s21_from_int_to_decimal(156, &a);
    s21_from_int_to_decimal(12, &b);
    
    int status = s21_div(a, b, NULL);
    ck_assert_int_eq(status, S21_ARITHMETIC_BAD_INPUT);
}
END_TEST

// Тесты с различными масштабами
START_TEST(test_arithmetic_with_scale) {
    s21_decimal a, b, result;
    
    // Тест: 1.5 + 2.3 = 3.8
    s21_from_int_to_decimal(15, &a);
    set_scale(&a, 1);  // 1.5
    
    s21_from_int_to_decimal(23, &b);
    set_scale(&b, 1);  // 2.3
    
    int status = s21_add(a, b, &result);
    ck_assert_int_eq(status, S21_ARITHMETIC_OK);
    ck_assert_int_eq(result.bits[0], 38);
    ck_assert_int_eq(get_scale(&result), 1);
}
END_TEST

// Тесты вспомогательных функций
START_TEST(test_s21_add_abs) {
    s21_decimal a, b, result;
    
    s21_from_int_to_decimal(123, &a);
    s21_from_int_to_decimal(456, &b);
    int status = s21_add_abs(a, b, &result);
    int result_int;
    s21_from_decimal_to_int(result, &result_int);
    
    ck_assert_int_eq(status, S21_ARITHMETIC_OK);
    ck_assert_int_eq(result_int, 579);
}
END_TEST

START_TEST(test_s21_sub_abs) {
    s21_decimal a, b, result;
    
    s21_from_int_to_decimal(456, &a);
    s21_from_int_to_decimal(123, &b);
    int status = s21_sub_abs(a, b, &result);
    int result_int;
    s21_from_decimal_to_int(result, &result_int);
    
    ck_assert_int_eq(status, S21_ARITHMETIC_OK);
    ck_assert_int_eq(result_int, 333);
}
END_TEST

START_TEST(test_s21_mul_abs) {
    s21_decimal a, b, result;
    
    s21_from_int_to_decimal(12, &a);
    s21_from_int_to_decimal(13, &b);
    int status = s21_mul_abs(a, b, &result);
    int result_int;
    s21_from_decimal_to_int(result, &result_int);
    
    ck_assert_int_eq(status, S21_ARITHMETIC_OK);
    ck_assert_int_eq(result_int, 156);
}
END_TEST

START_TEST(test_s21_div_abs) {
    s21_decimal a, b, result;
    
    s21_from_int_to_decimal(156, &a);
    s21_from_int_to_decimal(12, &b);
    int status = s21_div_abs(a, b, &result);
    int result_int;
    s21_from_decimal_to_int(result, &result_int);
    
    ck_assert_int_eq(status, S21_ARITHMETIC_OK);
    ck_assert_int_eq(result_int, 13);
}
END_TEST

START_TEST(test_s21_is_divisor_zero) {
    s21_decimal zero, non_zero;
    
    decimal_zero(&zero);
    s21_from_int_to_decimal(123, &non_zero);
    
    ck_assert_int_eq(s21_is_divisor_zero(zero), 1);
    ck_assert_int_eq(s21_is_divisor_zero(non_zero), 0);
}
END_TEST

START_TEST(test_s21_check_small_result) {
    s21_decimal small, normal;
    
    // Создаем очень маленькое число
    small.bits[0] = 5;
    small.bits[1] = 0;
    small.bits[2] = 0;
    small.bits[3] = 0;
    set_scale(&small, 28);  // 5 * 10^-28
    
    s21_from_int_to_decimal(123, &normal);
    
    ck_assert_int_eq(s21_check_small_result(small), 1);
    ck_assert_int_eq(s21_check_small_result(normal), 0);
}
END_TEST

// Дополнительные граничные тесты
START_TEST(test_arithmetic_edge_cases) {
    s21_decimal a, b, result;
    
    // Тест: максимальное положительное число
    a.bits[0] = 0xFFFFFFFF;
    a.bits[1] = 0xFFFFFFFF;
    a.bits[2] = 0xFFFFFFFF;
    a.bits[3] = 0;
    
    decimal_zero(&b);
    
    // Сложение с нулем должно работать
    int status = s21_add(a, b, &result);
    ck_assert_int_eq(status, S21_ARITHMETIC_OK);
    
    // Умножение на ноль должно давать ноль
    status = s21_mul(a, b, &result);
    ck_assert_int_eq(status, S21_ARITHMETIC_OK);
    ck_assert_int_eq(is_zero(result), 1);
}
END_TEST



START_TEST(test_s21_floor_positive_without_decimal) {
  s21_decimal value = { .bits = { 500, 0, 0, 0 } };
  set_scale(&value, 2);
  s21_decimal result;

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_int_eq(result.bits[0], 5);
}
END_TEST

START_TEST(test_s21_floor_positive_with_decimal) {
  s21_decimal value = { .bits = { 575, 0, 0, 0 } };
  set_scale(&value, 2);
  s21_decimal result;

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_int_eq(result.bits[0], 5);
}
END_TEST

START_TEST(test_s21_floor_negative_without_decimal) {
  s21_decimal value = { .bits = { 500, 0, 0, 0 } };
  set_scale(&value, 2);
  set_sign(&value, 1);
  s21_decimal result;

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_int_eq(result.bits[0], 5);
  ck_assert_int_eq(get_sign(&result), 1);
}
END_TEST

START_TEST(test_s21_floor_negative_with_decimal) {
  s21_decimal value = { .bits = { 575, 0, 0, 0 } };
  set_scale(&value, 2);
  set_sign(&value, 1);
  s21_decimal result;

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_int_eq(result.bits[0], 6);
  ck_assert_int_eq(get_sign(&result), 1);
}
END_TEST

START_TEST(test_s21_floor_negative_with_small_decimal) {
  s21_decimal value = { .bits = { 525, 0, 0, 0 } };
  set_scale(&value, 2);
  set_sign(&value, 1);
  s21_decimal result;

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_int_eq(result.bits[0], 6);
  ck_assert_int_eq(get_sign(&result), 1);
}
END_TEST

START_TEST(test_s21_floor_zero) {
  s21_decimal value = { .bits = { 0, 0, 0, 0 } };
  s21_decimal result;

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_int_eq(result.bits[0], 0);
}
END_TEST



START_TEST(test_s21_round_positive) {
  s21_decimal a, res;
  s21_from_float_to_decimal(2.3f, &a);
  ck_assert_int_eq(s21_round(a, &res), 0);
  float out = 0.0f;
  s21_from_decimal_to_float(res, &out);
  ck_assert_float_eq(out, 2.0f);
}
END_TEST

START_TEST(test_s21_round_half_up) {
  s21_decimal a, res;
  s21_from_float_to_decimal(3.5f, &a);
  ck_assert_int_eq(s21_round(a, &res), 0);
  float out = 0.0f;
  s21_from_decimal_to_float(res, &out);
  ck_assert_float_eq(out, 4.0f);
}
END_TEST

START_TEST(test_s21_round_negative) {
  s21_decimal a, res;
  s21_from_float_to_decimal(-1.5f, &a);
  ck_assert_int_eq(s21_round(a, &res), 0);
  float out = 0.0f;
  s21_from_decimal_to_float(res, &out);
  ck_assert_float_eq(out, -2.0f);
}
END_TEST

START_TEST(test_s21_round_integer_unchanged_positive) {
  s21_decimal a, res;
  s21_from_float_to_decimal(10.0f, &a);  // scale == 0
  ck_assert_int_eq(s21_round(a, &res), 0);
  float out = 0.0f;
  s21_from_decimal_to_float(res, &out);
  ck_assert_float_eq(out, 10.0f);
}
END_TEST

START_TEST(test_s21_round_integer_unchanged_negative) {
  s21_decimal a, res;
  s21_from_float_to_decimal(-10.0f, &a);  // scale == 0
  ck_assert_int_eq(s21_round(a, &res), 0);
  float out = 0.0f;
  s21_from_decimal_to_float(res, &out);
  ck_assert_float_eq(out, -10.0f);
}
END_TEST

START_TEST(test_s21_round_carry_propagation) {
  // Construye un valor tal que al redondear (half-up) incremente 0xFFFFFFFF -> 0 con acarreo a w1 y w2
  s21_decimal q;  // Q = [w2=1, w1=0xFFFFFFFF, w0=0xFFFFFFFF]
  set_decimal_null(&q);
  q.bits[0] = (int)0xFFFFFFFFu;
  q.bits[1] = (int)0xFFFFFFFFu;
  q.bits[2] = 1;

  s21_decimal t = q;
  int err = s21_mul_by_ten(&t);  // t = Q * 10
  ck_assert_int_eq(err, 0);
  // t += 5 para que el primer dígito fraccional sea 5 (trigger del redondeo half-up)
  for (int i = 0; i < 5; i++) {
    unsigned int prev0 = (unsigned int)t.bits[0];
    t.bits[0] += 1;
    if ((unsigned int)t.bits[0] < prev0) {
      unsigned int prev1 = (unsigned int)t.bits[1];
      t.bits[1] += 1;
      if ((unsigned int)t.bits[1] < prev1) {
        t.bits[2] += 1;
      }
    }
  }

  s21_decimal value = t;
  set_scale(&value, 1);  // value = (Q*10 + 5) / 10

  s21_decimal res;
  ck_assert_int_eq(s21_round(value, &res), 0);
  ck_assert_int_eq((unsigned int)res.bits[0], 0u);
  ck_assert_int_eq((unsigned int)res.bits[1], 0u);
  ck_assert_int_eq((unsigned int)res.bits[2], 2u);  // Q + 1 con acarreo doble => [2,0,0]
  ck_assert_int_eq(get_scale(&res), 0);
}
END_TEST

START_TEST(test_s21_truncate_positive_simple) {
  s21_decimal a, res;
  s21_from_float_to_decimal(3.7f, &a);
  ck_assert_int_eq(s21_truncate(a, &res), 0);
  float out = 0.0f;
  s21_from_decimal_to_float(res, &out);
  ck_assert_float_eq(out, 3.0f);
}
END_TEST

START_TEST(test_s21_truncate_negative_simple) {
  s21_decimal a, res;
  s21_from_float_to_decimal(-3.7f, &a);
  ck_assert_int_eq(s21_truncate(a, &res), 0);
  float out = 0.0f;
  s21_from_decimal_to_float(res, &out);
  ck_assert_float_eq(out, -3.0f);
}
END_TEST

START_TEST(test_s21_truncate_zero) {
  s21_decimal a, res;
  s21_from_float_to_decimal(0.75f, &a);
  ck_assert_int_eq(s21_truncate(a, &res), 0);
  float out = 1.0f;
  s21_from_decimal_to_float(res, &out);
  ck_assert_float_eq(out, 0.0f);
}
END_TEST

START_TEST(test_s21_truncate_integer_unchanged) {
  s21_decimal a, res;
  s21_from_float_to_decimal(10.0f, &a);
  ck_assert_int_eq(s21_truncate(a, &res), 0);
  float out = 0.0f;
  s21_from_decimal_to_float(res, &out);
  ck_assert_float_eq(out, 10.0f);
}
END_TEST

START_TEST(test_s21_truncate_bits_positive_scale2) {
  s21_decimal value = { .bits = { 575, 0, 0, 0 } };
  set_scale(&value, 2);
  s21_decimal result;
  ck_assert_int_eq(s21_truncate(value, &result), 0);
  ck_assert_int_eq(get_scale(&result), 0);
  ck_assert_int_eq(result.bits[0], 5);
  ck_assert_int_eq(get_sign(&result), 0);
}
END_TEST

START_TEST(test_s21_truncate_bits_negative_scale2) {
  s21_decimal value = { .bits = { 575, 0, 0, 0 } };
  set_scale(&value, 2);
  set_sign(&value, 1);
  s21_decimal result;
  ck_assert_int_eq(s21_truncate(value, &result), 0);
  ck_assert_int_eq(get_scale(&result), 0);
  ck_assert_int_eq(result.bits[0], 5);
  ck_assert_int_eq(get_sign(&result), 1);
}
END_TEST


START_TEST(test_s21_negate_positive_to_negative) {
  s21_decimal a, res;
  s21_from_float_to_decimal(1.5f, &a);
  ck_assert_int_eq(s21_negate(a, &res), 0);
  int sign = get_sign(&res);
  ck_assert_int_eq(sign, 1);
}
END_TEST

START_TEST(test_s21_negate_negative_to_positive) {
  s21_decimal a, res;
  s21_from_float_to_decimal(-1.5f, &a);
  ck_assert_int_eq(s21_negate(a, &res), 0);
  int sign = get_sign(&res);
  ck_assert_int_eq(sign, 0);
}
END_TEST


START_TEST(test_s21_from_int_to_decimal_positive) {
  int src = 123;
  s21_decimal dst;
  int result = s21_from_int_to_decimal(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(dst.bits[0], 123);
  ck_assert_int_eq(dst.bits[1], 0);
  ck_assert_int_eq(dst.bits[2], 0);
  ck_assert_int_eq(get_scale(&dst), 0);
  ck_assert_int_eq(get_sign(&dst), 0);
}
END_TEST

START_TEST(test_s21_from_int_to_decimal_negative) {
  int src = -456;
  s21_decimal dst;
  int result = s21_from_int_to_decimal(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(dst.bits[0], 456);
  ck_assert_int_eq(get_sign(&dst), 1);
}
END_TEST

START_TEST(test_s21_from_int_to_decimal_zero) {
  int src = 0;
  s21_decimal dst;
  int result = s21_from_int_to_decimal(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(is_zero(dst), 1);
  ck_assert_int_eq(get_scale(&dst), 0);
  ck_assert_int_eq(get_sign(&dst), 0);
}
END_TEST

START_TEST(test_s21_from_int_to_decimal_max) {
  int src = INT_MAX;
  s21_decimal dst;
  int result = s21_from_int_to_decimal(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(dst.bits[0], INT_MAX);
  ck_assert_int_eq(dst.bits[1], 0);
  ck_assert_int_eq(dst.bits[2], 0);
}
END_TEST

START_TEST(test_s21_from_int_to_decimal_min) {
  int src = INT_MIN;
  s21_decimal dst;
  int result = s21_from_int_to_decimal(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(dst.bits[0], (unsigned int)(-(long long)INT_MIN));
  ck_assert_int_eq(get_sign(&dst), 1);
}
END_TEST


START_TEST(test_s21_from_float_to_decimal_integer) {
  float src = 123.0f;
  s21_decimal dst;
  int result = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(dst.bits[0], 123);
  ck_assert_int_eq(get_scale(&dst), 0);
}
END_TEST

START_TEST(test_s21_from_float_to_decimal_fraction) {
  float src = 123.456f;
  s21_decimal dst;
  int result = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(result, 0);
  // Проверяем, что 123.456 представлено как 123456 с масштабом 3
  ck_assert_int_eq(dst.bits[0], 123456);
  ck_assert_int_eq(get_scale(&dst), 3);
}
END_TEST

START_TEST(test_s21_from_float_to_decimal_small) {
  float src = 1e-29f;  // Слишком маленькое число
  s21_decimal dst;
  int result = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(result, 1);  // Ожидаем ошибку
  ck_assert_int_eq(is_zero(dst), 1);  // Должно быть 0
}
END_TEST

START_TEST(test_s21_from_float_to_decimal_large) {
  // Создаем число больше максимального decimal
  float src = 1e30f;  // 10^30 > 7.9e28
  s21_decimal dst;
  int result = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(result, 1);  // Ожидаем ошибку
}
END_TEST

START_TEST(test_s21_from_float_to_decimal_precision) {
  float src = 12345678.0f;  // 8 значимых цифр
  s21_decimal dst;
  int result = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(result, 0);
  // Проверяем, что число округлено до 7 значимых цифр (1234568 * 10)
  ck_assert_int_eq(dst.bits[0], 12345680);
  ck_assert_int_eq(get_scale(&dst), 0);
}
END_TEST

START_TEST(test_s21_from_float_to_decimal_negative) {
  float src = -987.65f;
  s21_decimal dst;
  int result = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(dst.bits[0], 98765);
  ck_assert_int_eq(get_scale(&dst), 2);
  ck_assert_int_eq(get_sign(&dst), 1);
}
END_TEST

START_TEST(test_s21_from_float_to_decimal_edge) {
  float src = 79228162514264337593543950335.0f;  // Максимальное значение
  s21_decimal dst;
  int result = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(result, 0);
  // Проверяем, что значение корректно представлено
  ck_assert_int_eq(dst.bits[0], 0xFFFFFFFF);
  ck_assert_int_eq(dst.bits[1], 0xFFFFFFFF);
  ck_assert_int_eq(dst.bits[2], 0xFFFFFFFF);
  ck_assert_int_eq(get_scale(&dst), 0);
}
END_TEST


START_TEST(test_s21_from_decimal_to_int_positive) {
  s21_decimal src = {{123, 0, 0, 0}};
  int dst;
  int result = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(dst, 123);
}
END_TEST

START_TEST(test_s21_from_decimal_to_int_negative) {
  s21_decimal src = {{456, 0, 0, 0}};
  set_sign(&src, 1);
  int dst;
  int result = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(dst, -456);
}
END_TEST

START_TEST(test_s21_from_decimal_to_int_with_fraction) {
  s21_decimal src = {{1234, 0, 0, 0}};
  set_scale(&src, 1);  // 123.4
  int dst;
  int result = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(dst, 123);  // Дробная часть отбрасывается
}
END_TEST

START_TEST(test_s21_from_decimal_to_int_zero) {
  s21_decimal src;
  decimal_zero(&src);
  int dst;
  int result = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(dst, 0);
}
END_TEST

START_TEST(test_s21_from_decimal_to_int_overflow) {
  s21_decimal src;
  // Максимальное значение decimal, которое больше INT_MAX
  src.bits[0] = 0xFFFFFFFF;
  src.bits[1] = 0xFFFFFFFF;
  src.bits[2] = 0xFFFFFFFF;
  set_scale(&src, 0);
  
  int dst;
  int result = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(result, 1);  // Ожидаем ошибку переполнения
}
END_TEST

START_TEST(test_s21_from_decimal_to_int_negative_overflow) {
  s21_decimal src;
  // Минимальное значение decimal, которое меньше INT_MIN
  src.bits[0] = 0xFFFFFFFF;
  src.bits[1] = 0xFFFFFFFF;
  src.bits[2] = 0xFFFFFFFF;
  set_sign(&src, 1);
  set_scale(&src, 0);
  
  int dst;
  int result = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(result, 1);  // Ожидаем ошибку переполнения
}
END_TEST




START_TEST(test_s21_from_decimal_to_float_integer) {
  s21_decimal src = {{123, 0, 0, 0}};
  float dst;
  int result = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(dst, 123.0f, 1e-6f);
}
END_TEST

START_TEST(test_s21_from_decimal_to_float_fraction) {
  s21_decimal src = {{12345, 0, 0, 0}};
  set_scale(&src, 2);  // 123.45
  float dst;
  int result = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(dst, 123.45f, 1e-6f);
}
END_TEST

START_TEST(test_s21_from_decimal_to_float_large) {
  s21_decimal src;
  // Максимальное значение decimal
  src.bits[0] = 0xFFFFFFFF;
  src.bits[1] = 0xFFFFFFFF;
  src.bits[2] = 0xFFFFFFFF;
  set_scale(&src, 0);
  
  float dst;
  int result = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_float_eq(dst, 79228162514264337593543950335.0f);
}
END_TEST

START_TEST(test_s21_from_decimal_to_float_small) {
  s21_decimal src = {{1, 0, 0, 0}};
  set_scale(&src, 28);  // 1e-28
  float dst;
  int result = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(dst, 1e-28f, 1e-30f);
}
END_TEST

START_TEST(test_s21_from_decimal_to_float_negative) {
  s21_decimal src = {{789, 0, 0, 0}};
  set_sign(&src, 1);
  float dst;
  int result = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(dst, -789.0f, 1e-6f);
}
END_TEST

START_TEST(test_s21_from_decimal_to_float_zero) {
  s21_decimal src;
  decimal_zero(&src);
  float dst;
  int result = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_float_eq(dst, 0.0f);
}
END_TEST

START_TEST(test_s21_from_decimal_to_float_precision) {
  s21_decimal src = {{12345678, 0, 0, 0}};
  set_scale(&src, 3);  // 12345.678
  float dst;
  int result = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(result, 0);
  // Проверяем, что точность float сохранена
  ck_assert_float_eq_tol(dst, 12345.678f, 0.001f);
}
END_TEST




int main(void) {
  Suite *s = s21_decimal_suite();
  SRunner *sr = srunner_create(s);
  srunner_run_all(sr, CK_VERBOSE);
  int number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return (number_failed == 0) ? 0 : 1;
}



